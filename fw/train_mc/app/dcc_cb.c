#include "dcc.h"

#include "led_drv.h"

void dcc_dc_cb_decoder_ctrl_reset(bool is_hard_reset) {}
void dcc_dc_cb_decoder_ctrl_set_adv_addr(bool en) {}
void dcc_dc_cb_consist_ctrl(bool reversed, uint8_t addr_consist) {}

void dcc_dc_cb_decoder_ctrl_ack_req(void) { railcom_ack_req(); }

void dcc_dc_cb_spd_128(uint8_t code)
{
	led_drv_set_led(LED_HEADLIGHT_FRONT, LED_MODE_FLASH_10HZ);
}

void dcc_dc_cb_spd_28(uint8_t value, bool fwd)
{
	led_drv_set_led(fwd ? LED_CAB_L : LED_CAB_R, LED_MODE_FLASH_10HZ);
}

void dcc_dc_cb_an_func(uint8_t addr, uint8_t value)
{
	led_drv_set_led(LED_HEADLIGHT_REAR, value);
}

void dcc_dc_cb_cmd_func_grp1(uint8_t value) {}
void dcc_dc_cb_cmd_func_grp2(uint8_t value) {}
void dcc_dc_cb_feat_expansion(uint8_t cmd, const uint8_t *data, uint32_t sz) {}
void dcc_dc_cb_cmd_pom_rd_1byte(uint16_t reg) {}
void dcc_dc_cb_cmd_pom_rd_4byte(uint16_t reg) {}
void dcc_dc_cb_cmd_pom_wr_1byte(uint16_t reg, uint8_t value) {}
void dcc_dc_cb_cmd_pom_wr_1bit(uint16_t reg, uint8_t bit_pos, bool value) {}