#include "dcc.h"
#include <stdlib.h>

void dcc_cd_add_pkt(const uint8_t *data, uint32_t sz)
{
	uint8_t checksum = 0;
	for(uint32_t i = 0; i < sz; i++)
	{
		checksum ^= data[i];
	}

	for(uint8_t i = 0; i < 12; i++) // preamble
		dcc_cd_add_bit(true);

	dcc_cd_add_bit(false); // start bit

	for(uint32_t i = 0; i < sz; i++)
	{
		for(uint8_t j = 0; j < 8; j++)
			dcc_cd_add_bit(data[i] & (1 << (7 - j)));

		dcc_cd_add_bit(false); // start bit
	}

	for(uint8_t j = 0; j < 8; j++)
		dcc_cd_add_bit(checksum & (1 << (7 - j)));

	dcc_cd_add_bit(true); // end bit

	dcc_cd_add_cutout();
	dcc_stat.pkt_tx++;
}

static void add_pkt_pl1(uint8_t addr, uint8_t data)
{
	uint8_t buf[DCC_MAX_BYTES] = {0};
	uint32_t l = 0;
	buf[l++] = addr;
	buf[l++] = data;
	dcc_cd_add_pkt(buf, l);
}

static void add_pkt_pl2(uint8_t addr, uint8_t data1, uint8_t data2)
{
	uint8_t buf[DCC_MAX_BYTES] = {0};
	uint32_t l = 0;
	buf[l++] = addr;
	buf[l++] = data1;
	buf[l++] = data2;
	dcc_cd_add_pkt(buf, l);
}

void dcc_cd_decoder_ctrl_reset(uint8_t addr, bool is_hard_reset) { add_pkt_pl1(addr, DCC_CMD_DECODER_CONSIST_CTRL | (0 << 3) | (is_hard_reset ? 1 : 0)); }
void dcc_cd_decoder_ctrl_set_adv_addr(uint8_t addr, bool en) { add_pkt_pl1(addr, DCC_CMD_DECODER_CONSIST_CTRL | (5 << 1) | ((en ? 1 : 0) << 0)); }
void dcc_cd_decoder_ctrl_ack_req(uint8_t addr) { add_pkt_pl1(addr, DCC_CMD_DECODER_CONSIST_CTRL | (7 << 1) | (1 << 0)); }

void dcc_cd_consist_ctrl(uint8_t addr, bool reversed, uint8_t addr_consist) { add_pkt_pl2(addr, DCC_CMD_DECODER_CONSIST_CTRL | (1 << 4) | 2 | ((reversed ? 0 : 1) << 0), addr_consist & 0x7F); }

void dcc_cd_cmd_advanced(uint8_t addr, uint8_t cmd, uint8_t val) { add_pkt_pl2(addr, DCC_CMD_ADV | (cmd & 0x1F), val); }

/// @param speed 0/1 - stop,
void dcc_cd_cmd_speed_128(uint8_t addr, int8_t speed, bool emcy_stop)
{
	uint8_t spd_val = 1; // emcy
	if(emcy_stop == false)
	{
		int8_t abs_spd = abs(speed);
		if(abs_spd < 2) abs_spd = 0; // 0/1: stop
		spd_val = abs_spd & 0x7F;
	}
	dcc_cd_cmd_advanced(addr, 0x1F, ((speed >= 0) ? 0x80 : 0x00) | spd_val);
}

void dcc_cd_cmd_speed_28(uint8_t addr, int8_t speed, bool emcy_stop)
{
	uint8_t spd_cmd = speed < 0 ? DCC_CMD_SPEED_DIR_REV : DCC_CMD_SPEED_DIR_FWD;
	uint8_t spd_bits = 0x10; // emcy

	if(emcy_stop == false)
	{
		int8_t abs_spd = abs(speed);
		if(abs_spd > 28) abs_spd = 28;
		if(abs_spd <= 1)
		{
			spd_bits = 0; // stop
		}
		else
		{
			uint8_t step = abs_spd + 2;
			spd_bits = ((step & 0x01) << 4) | ((step & 0x1E) >> 1);
		}
	}

	uint8_t buf[DCC_MAX_BYTES] = {0};
	uint32_t l = 0;
	buf[l++] = addr;
	buf[l++] = spd_cmd | spd_bits;

	dcc_cd_add_pkt(buf, l);
}

void dcc_cd_cmd_analog_func(uint8_t addr, uint8_t out, uint8_t value)
{
	uint8_t buf[DCC_MAX_BYTES] = {0};
	uint32_t l = 0;
	buf[l++] = addr;
	buf[l++] = DCC_CMD_ADV | 0x1D;
	buf[l++] = out;
	buf[l++] = value;

	dcc_cd_add_pkt(buf, l);
}

void dcc_cd_cmd_func_grp1(uint8_t addr, uint8_t value) { add_pkt_pl1(addr, DCC_CMD_FGRP_1 | (value & 0x1F)); }

void dcc_cd_cmd_func_grp2(uint8_t addr, uint8_t value) { add_pkt_pl1(addr, DCC_CMD_FGRP_2 | (value & 0x1F)); }

void dcc_cd_feat_expansion(uint8_t addr, uint8_t cmd, const uint8_t *data, uint32_t sz)
{
	if(sz < 1) return;
	uint8_t buf[DCC_MAX_BYTES] = {0};
	uint32_t l = 0;
	buf[l++] = addr;
	buf[l++] = DCC_CMD_FEAT_EXP | (cmd & 0x1F);
	for(uint32_t j = 0; j < sz; j++)
	{
		buf[l++] = data[j];
	}

	dcc_cd_add_pkt(buf, l);
}

void dcc_cd_cmd_pom(uint8_t addr, uint8_t op, uint16_t reg, uint8_t value)
{
	uint8_t buf[DCC_MAX_BYTES] = {0};
	uint32_t l = 0;
	buf[l++] = addr;
	buf[l++] = DCC_CMD_CV | ((op & 0x3) << 2) | ((reg >> 8) & 0x03);
	buf[l++] = reg & 0xFF;
	buf[l++] = value;

	dcc_cd_add_pkt(buf, l);
}

void dcc_cd_cmd_pom_rd_1byte(uint8_t addr, uint16_t reg) { dcc_cd_cmd_pom(addr, CV_OP_RD_1B, reg, 0); }
void dcc_cd_cmd_pom_rd_4byte(uint8_t addr, uint16_t reg) { dcc_cd_cmd_pom(addr, CV_OP_RD_4B, reg, 0); }
void dcc_cd_cmd_pom_wr_1byte(uint8_t addr, uint16_t reg, uint8_t value) { dcc_cd_cmd_pom(addr, CV_OP_WR_1B, reg, value); }
void dcc_cd_cmd_pom_wr_1bit(uint8_t addr, uint16_t reg, uint8_t bit_pos, bool value) { dcc_cd_cmd_pom(addr, CV_OP_WR_1b, reg, 0xF0 | (value ? 0x8 : 0) | (bit_pos & 0x7)); }
