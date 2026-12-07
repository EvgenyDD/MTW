#include "dcc_fb.h"
#include "dcc.h"
#include "driver/uart.h"
#include "esp_attr.h"
#include "esp_intr_alloc.h"
#include "esp_timer.h"
#include "soc/uart_reg.h"
#include "soc/uart_struct.h"

extern volatile uint8_t cutout_it;

#define UART_NUM UART_NUM_1
#define UART_DEV (&UART1)
#define RX_PIN 25

#define RC_FIFO_SIZE 128

typedef struct __attribute__((packed))
{
	uint8_t cutout_id;
	uint8_t data;
} rc_fifo_item_t;

typedef struct
{
	rc_fifo_item_t buf[RC_FIFO_SIZE];
	volatile uint8_t head;
	volatile uint8_t tail;
	volatile uint32_t overflow_cnt;
} rc_fifo_t;

static rc_fifo_t rc_fifo = {0};
static intr_handle_t uart_intr_handle = NULL;

static void IRAM_ATTR uart1_intr_handler(void *arg)
{
	uint32_t status = UART_DEV->int_st.val;

	while(UART_DEV->status.rxfifo_cnt > 0)
	{
		volatile uint8_t rx_byte = UART_DEV->fifo.rw_byte;
		volatile uint8_t current_cutout = cutout_it;

		volatile uint8_t head = rc_fifo.head;
		volatile uint8_t next_head = (head + 1) % RC_FIFO_SIZE;

		if(next_head != rc_fifo.tail)
		{
			rc_fifo.buf[head].cutout_id = current_cutout;
			rc_fifo.buf[head].data = rx_byte;
			rc_fifo.head = next_head;
		}
		else
		{
			rc_fifo.overflow_cnt++;
		}
	}

	if(status & UART_RXFIFO_OVF_INT_ST_M)
	{
		UART_DEV->conf0.rxfifo_rst = 1;
		UART_DEV->conf0.rxfifo_rst = 0;
	}

	UART_DEV->int_clr.val = status;
}

bool dcc_fb_pop(uint8_t *cutout_id, uint8_t *data)
{
	volatile uint8_t tail = rc_fifo.tail;
	if(tail == rc_fifo.head) return false;

	rc_fifo_item_t item = rc_fifo.buf[tail];
	rc_fifo.tail = (tail + 1) % RC_FIFO_SIZE;

	*cutout_id = item.cutout_id;
	*data = item.data;
	return true;
}

static uint8_t pkt_buf[8];
static uint8_t pkt_len = 0;
static uint8_t current_cutout = 0;
static int64_t last_byte_time_us = 0;

void dcc_fb_poll(void)
{
	uint8_t cid, byte;
	int64_t now_us = esp_timer_get_time();

	while(dcc_fb_pop(&cid, &byte))
	{
		now_us = esp_timer_get_time();

		if(pkt_len > 0 && cid != current_cutout)
		{
			if(pkt_len == 2 || pkt_len == 8) railcom_decode(pkt_buf, pkt_len);
			pkt_len = 0;
		}

		if(pkt_len == 0) current_cutout = cid;

		if(pkt_len < 8)
		{
			pkt_buf[pkt_len++] = byte;
			last_byte_time_us = now_us;

			if(pkt_len == 8)
			{
				railcom_decode(pkt_buf, 8);
				pkt_len = 0;
			}
		}
		else
		{
			pkt_len = 0;
		}
	}

	if(pkt_len > 0)
	{
		int64_t elapsed_us = now_us - last_byte_time_us;
		if(pkt_len == 2)
		{
			if(elapsed_us >= 1000)
			{
				railcom_decode(pkt_buf, 2);
				pkt_len = 0;
			}
		}
		else
		{
			if(elapsed_us >= 1000) pkt_len = 0;
		}
	}
}

void dcc_dc_cb_init(void)
{
	uart_config_t uart_config = {
		.baud_rate = 250000,
		.data_bits = UART_DATA_8_BITS,
		.parity = UART_PARITY_DISABLE,
		.stop_bits = UART_STOP_BITS_1,
		.flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
		.source_clk = UART_SCLK_DEFAULT,
	};

	ESP_ERROR_CHECK(uart_param_config(UART_NUM, &uart_config));
	ESP_ERROR_CHECK(uart_set_pin(UART_NUM, UART_PIN_NO_CHANGE, RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));

	// Disable all UART interrupts and clear the hardware RX FIFO
	UART_DEV->int_ena.val = 0;
	UART_DEV->conf0.rxfifo_rst = 1;
	UART_DEV->conf0.rxfifo_rst = 0;
	UART_DEV->int_clr.val = 0xFFFFFFFF;

	// Interrupt trigger threshold = 1 byte
	UART_DEV->conf1.rxfifo_full_thrhd = 1;
	// Disable the RX timeout, since we capture each byte immediately via rxfifo_full_thrhd = 1
	UART_DEV->conf1.rx_tout_en = 0;

	UART_DEV->int_ena.rxfifo_full = 1;
	UART_DEV->int_ena.rxfifo_ovf = 1;

	ESP_ERROR_CHECK(esp_intr_alloc(ETS_UART1_INTR_SOURCE, ESP_INTR_FLAG_IRAM, uart1_intr_handler, NULL, &uart_intr_handle));
}
