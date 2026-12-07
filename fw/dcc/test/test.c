#include "../dcc.h"
#include <stdio.h>

int cnt_cb = 0;

dcc_stat_t dcc_stat = {0};

void dcc_dc_cb_spd_128(uint8_t code)
{
	cnt_cb++;
	printf(" [===%s===%d]", __func__, code);
}

void dcc_dc_cb_an_func(uint8_t addr, uint8_t value)
{
	cnt_cb++;
	printf(" [===%s===%d %d]", __func__, addr, value);
}

void dcc_dc_cb_spd_28(uint8_t value, bool fwd)
{
	cnt_cb++;
	printf(" [===%s===%d]", __func__, value);
}

void dcc_dc_cb_cmd_func_grp1(uint8_t value)
{
	cnt_cb++;
	printf(" [===%s===%d]", __func__, value);
}

void dcc_dc_cb_cmd_func_grp2(uint8_t value)
{
	cnt_cb++;
	printf(" [===%s===%d]", __func__, value);
}

void dcc_dc_cb_feat_expansion(uint8_t cmd, const uint8_t *data, uint32_t sz)
{
	cnt_cb++;
	printf(" [===%s===%d: (N=%d)]", __func__, cmd, sz);
}

void dcc_dc_cb_cmd_pom_rd_1byte(uint16_t reg)
{
	cnt_cb++;
	printf(" [===%s===%d]", __func__, reg);
}
void dcc_dc_cb_cmd_pom_rd_4byte(uint16_t reg)
{
	cnt_cb++;
	printf(" [===%s===%d]", __func__, reg);
}
void dcc_dc_cb_cmd_pom_wr_1byte(uint16_t reg, uint8_t value)
{
	cnt_cb++;
	printf(" [===%s===%d:%d]", __func__, reg, value);
}
void dcc_dc_cb_cmd_pom_wr_1bit(uint16_t reg, uint8_t bit_pos, bool value)
{
	cnt_cb++;
	printf(" [===%s===%d:%d]", __func__, reg, value);
}

void dcc_dc_cb_decoder_ctrl_reset(bool is_hard_reset)
{
	cnt_cb++;
	printf(" [===%s===%d]", __func__, is_hard_reset);
}
void dcc_dc_cb_decoder_ctrl_set_adv_addr(bool en)
{
	cnt_cb++;
	printf(" [===%s===%d]", __func__, en);
}
void dcc_dc_cb_decoder_ctrl_ack_req(void)
{
	cnt_cb++;
	printf(" [===%s===]", __func__);
}
void dcc_dc_cb_consist_ctrl(bool reversed, uint8_t addr_consist)
{
	cnt_cb++;
	printf(" [===%s===%d %d]", __func__, reversed, addr_consist);
}

uint8_t g_dcc_self_id = 1;

#include "../dcc_coder.c"
#include "../dcc_decoder.c"

static uint32_t c = 0;

void dcc_cd_add_bit(bool is_1)
{
	int8_t v = is_1 ? 2 : 1;
	printf("%c", is_1 ? '1' : '0');
	dcc_dc_push(is_1 ? DCC_BIT_1 : DCC_BIT_0);
	dcc_dc_poll();
	dcc_dc_push(-1 * (is_1 ? DCC_BIT_1 : DCC_BIT_0));
	dcc_dc_poll();
	c++;
	if(c == 12) printf(" ");
	if(c >= 13)
	{
		if(((c - 12) % 9) == 0) printf(" ");
		if(((c - 12) % 9) == 1) printf(" ");
	}
}

void dcc_cd_add_cutout(void) {}

#define W(cmd)    \
	cmd;          \
	printf("\n"); \
	c = 0;        \
	cnt_send++;

int main(void)
{
	uint8_t loco_addr = 1;
	int cnt_send = 0;
	W(dcc_cd_decoder_ctrl_reset(loco_addr, false));
	W(dcc_cd_decoder_ctrl_set_adv_addr(loco_addr, true));
	W(dcc_cd_decoder_ctrl_ack_req(loco_addr));
	W(dcc_cd_consist_ctrl(loco_addr, false, 123));
	W(dcc_cd_cmd_speed_128(loco_addr, 27, false));
	W(dcc_cd_cmd_speed_28(loco_addr, 7, false));
	W(dcc_cd_cmd_speed_28(loco_addr, -8, false));
	W(dcc_cd_cmd_analog_func(loco_addr, 0xAA, 0x55));
	W(dcc_cd_cmd_func_grp1(loco_addr, 0xBB));
	W(dcc_cd_cmd_func_grp2(loco_addr, 0xCC));
	uint8_t arr[2] = {0xAA, 0x55};
	W(dcc_cd_feat_expansion(loco_addr, 5, arr, 1));
	W(dcc_cd_cmd_pom_rd_1byte(loco_addr, 10));
	W(dcc_cd_cmd_pom_rd_4byte(loco_addr, 11));
	W(dcc_cd_cmd_pom_wr_1byte(loco_addr, 10, 10));
	W(dcc_cd_cmd_pom_wr_1bit(loco_addr, 10, 2, 1));

	if(cnt_cb == 0) printf("[E] cnt_cb is 0\n");
	if(cnt_cb != cnt_send) printf("[E] cnt_cb (%d) != cnt_send (%d)\n", cnt_cb, cnt_send);

	return cnt_cb == 0 || cnt_cb != cnt_send;
}