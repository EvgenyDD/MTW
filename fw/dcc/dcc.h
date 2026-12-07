#ifndef DRIVE_H__
#define DRIVE_H__

#include "cv.h"
#include "dcc_def.h"
#include "dcc_hw.h"
#include "railcom.h"
#include <stdbool.h>
#include <stdint.h>

typedef struct
{
	uint32_t pkt_tx, pkt_rx;
	uint32_t err_crc, err_preamble_short, err_ovf_len;
	struct
	{
		uint32_t pkt_tx;
	} rc; // railcom

} dcc_stat_t;

// hw
void dcc_hw_init(void);
void dcc_cd_add_bit(bool is_1);
void dcc_cd_add_cutout(void);

// Decoder
void dcc_dc_push(int8_t pulse);
void dcc_dc_poll(void);

// Coder
void dcc_cd_add_pkt(const uint8_t *data, uint32_t sz);

void dcc_cd_decoder_ctrl_reset(uint8_t addr, bool is_hard_reset);
void dcc_cd_decoder_ctrl_set_adv_addr(uint8_t addr, bool en);
void dcc_cd_decoder_ctrl_ack_req(uint8_t addr);
void dcc_cd_consist_ctrl(uint8_t addr, bool reversed, uint8_t addr_consist);
void dcc_cd_cmd_advanced(uint8_t addr, uint8_t cmd, uint8_t val);
void dcc_cd_cmd_speed_128(uint8_t addr, int8_t speed, bool emcy_stop);
void dcc_cd_cmd_speed_28(uint8_t addr, int8_t speed, bool emcy_stop);
void dcc_cd_cmd_analog_func(uint8_t addr, uint8_t out, uint8_t value);
void dcc_cd_cmd_func_grp1(uint8_t addr, uint8_t value);
void dcc_cd_cmd_func_grp2(uint8_t addr, uint8_t value);
void dcc_cd_feat_expansion(uint8_t addr, uint8_t cmd, const uint8_t *data, uint32_t sz);
void dcc_cd_cmd_pom(uint8_t addr, uint8_t op, uint16_t reg, uint8_t value);
void dcc_cd_cmd_pom_rd_1byte(uint8_t addr, uint16_t reg);
void dcc_cd_cmd_pom_rd_4byte(uint8_t addr, uint16_t reg);
void dcc_cd_cmd_pom_wr_1byte(uint8_t addr, uint16_t reg, uint8_t value);
void dcc_cd_cmd_pom_wr_1bit(uint8_t addr, uint16_t reg, uint8_t bit_pos, bool value);

// Decoder callbacks
extern void dcc_dc_cb_decoder_ctrl_reset(bool is_hard_reset);
extern void dcc_dc_cb_decoder_ctrl_set_adv_addr(bool en);
extern void dcc_dc_cb_decoder_ctrl_ack_req(void);
extern void dcc_dc_cb_consist_ctrl(bool reversed, uint8_t addr_consist);
extern void dcc_dc_cb_spd_128(uint8_t code);
extern void dcc_dc_cb_spd_28(uint8_t value, bool fwd);
extern void dcc_dc_cb_an_func(uint8_t addr, uint8_t value);
extern void dcc_dc_cb_cmd_func_grp1(uint8_t value);
extern void dcc_dc_cb_cmd_func_grp2(uint8_t value);
extern void dcc_dc_cb_feat_expansion(uint8_t cmd, const uint8_t *data, uint32_t sz);
extern void dcc_dc_cb_cmd_pom_rd_1byte(uint16_t reg);
extern void dcc_dc_cb_cmd_pom_rd_4byte(uint16_t reg);
extern void dcc_dc_cb_cmd_pom_wr_1byte(uint16_t reg, uint8_t value);
extern void dcc_dc_cb_cmd_pom_wr_1bit(uint16_t reg, uint8_t bit_pos, bool value);

/////

#ifdef PROTO_DEBUG
#define PRINTF(fmt, ...) printf(fmt, ##__VA_ARGS__)
#else
#define PRINTF(fmt, ...) ;
#endif

/////

extern uint8_t g_dcc_self_id;
extern dcc_stat_t dcc_stat;

#endif // DRIVE_H__