// SPDX-License-Identifier: GPL-2.0
/*
 * JD9365 8-inch WXGA (800x1280) BOE MIPI-DSI panel driver
 * for Acer One 8 T4-82L (jd9365_dy080018_iwxim31a_a1_wxga_boe8)
 *
 * Timing, power sequence, and DSI init table extracted from stock firmware.
 */

#include <linux/string.h>
#include <linux/kernel.h>
#include <linux/gpio.h>
#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/delay.h>

#include "lcm_drv.h"

#define FRAME_WIDTH		(800)
#define FRAME_HEIGHT		(1280)
#define PHYSICAL_WIDTH		(108)
#define PHYSICAL_HEIGHT		(173)

#define REGFLAG_DELAY		0xFFFE
#define REGFLAG_END_OF_TABLE	0xFFFF

static struct LCM_UTIL_FUNCS lcm_util = { 0 };

#define UDELAY(n)		(lcm_util.udelay(n))
#define MDELAY(n)		(lcm_util.mdelay(n))

#define dsi_set_cmdq_V2(cmd, count, ppara, force_update) \
	lcm_util.dsi_set_cmdq_V2(cmd, count, ppara, force_update)
#define dsi_set_cmdq(pdata, queue_size, force_update) \
	lcm_util.dsi_set_cmdq(pdata, queue_size, force_update)

struct LCM_setting_table {
	unsigned int cmd;
	unsigned char count;
	unsigned char para_list[64];
};

static int gpio_pwr18 = -1;
static int gpio_pwr33 = -1;
static int gpio_rst = -1;
static int gpio_stby = -1;
static bool gpios_initialized;

static void lcm_init_gpios(void)
{
	struct device_node *np;

	if (gpios_initialized)
		return;

	np = of_find_compatible_node(NULL, NULL, "elink,lcm");
	if (np) {
		gpio_pwr18 = of_get_named_gpio(np, "pwr18-gpios", 0);
		gpio_pwr33 = of_get_named_gpio(np, "pwr33-gpios", 0);
		gpio_rst   = of_get_named_gpio(np, "rst-gpios", 0);
		gpio_stby  = of_get_named_gpio(np, "stby-gpios", 0);
		of_node_put(np);
	}

	/* Fallback to verified Acer One 8 T4-82L stock DTB GPIOs */
	if (!gpio_is_valid(gpio_pwr18))
		gpio_pwr18 = 175;
	if (!gpio_is_valid(gpio_pwr33))
		gpio_pwr33 = 176;
	if (!gpio_is_valid(gpio_rst))
		gpio_rst = 45;
	if (!gpio_is_valid(gpio_stby))
		gpio_stby = 44;

	pr_info("[LCM] jd9365_dy080018 gpios: pwr18=%d pwr33=%d rst=%d stby=%d\n",
		gpio_pwr18, gpio_pwr33, gpio_rst, gpio_stby);

	if (gpio_is_valid(gpio_pwr18))
		gpio_request(gpio_pwr18, "lcm_pwr18");
	if (gpio_is_valid(gpio_pwr33))
		gpio_request(gpio_pwr33, "lcm_pwr33");
	if (gpio_is_valid(gpio_rst))
		gpio_request(gpio_rst, "lcm_rst");
	if (gpio_is_valid(gpio_stby))
		gpio_request(gpio_stby, "lcm_stby");

	gpios_initialized = true;
}

static void lcm_set_gpio(int gpio, int val)
{
	if (!gpio_is_valid(gpio))
		return;
	gpio_direction_output(gpio, val);
	gpio_set_value(gpio, val);
}

static struct LCM_setting_table lcm_initialization_setting[] = {
	{0xe0, 1, {0x00}},
	{0xe1, 1, {0x93}},
	{0xe2, 1, {0x65}},
	{0xe3, 1, {0xf8}},
	{0x80, 1, {0x03}},
	{0xe0, 1, {0x01}},
	{0x00, 1, {0x00}},
	{0x01, 1, {0x4e}},
	{0x03, 1, {0x00}},
	{0x04, 1, {0x65}},
	{0x0c, 1, {0x74}},
	{0x17, 1, {0x00}},
	{0x18, 1, {0xb7}},
	{0x19, 1, {0x00}},
	{0x1a, 1, {0x00}},
	{0x1b, 1, {0xb7}},
	{0x1c, 1, {0x00}},
	{0x24, 1, {0xfe}},
	{0x37, 1, {0x19}},
	{0x38, 1, {0x05}},
	{0x39, 1, {0x00}},
	{0x3a, 1, {0x01}},
	{0x3b, 1, {0x01}},
	{0x3c, 1, {0x70}},
	{0x3d, 1, {0xff}},
	{0x3e, 1, {0xff}},
	{0x3f, 1, {0xff}},
	{0x40, 1, {0x06}},
	{0x41, 1, {0xa0}},
	{0x43, 1, {0x1e}},
	{0x44, 1, {0x0f}},
	{0x45, 1, {0x28}},
	{0x4b, 1, {0x04}},
	{0x55, 1, {0x02}},
	{0x56, 1, {0x01}},
	{0x57, 1, {0xa9}},
	{0x58, 1, {0x0a}},
	{0x59, 1, {0x0a}},
	{0x5a, 1, {0x37}},
	{0x5b, 1, {0x19}},
	{0x5d, 1, {0x78}},
	{0x5e, 1, {0x63}},
	{0x5f, 1, {0x54}},
	{0x60, 1, {0x49}},
	{0x61, 1, {0x45}},
	{0x62, 1, {0x38}},
	{0x63, 1, {0x3d}},
	{0x64, 1, {0x28}},
	{0x65, 1, {0x43}},
	{0x66, 1, {0x41}},
	{0x67, 1, {0x43}},
	{0x68, 1, {0x62}},
	{0x69, 1, {0x50}},
	{0x6a, 1, {0x57}},
	{0x6b, 1, {0x49}},
	{0x6c, 1, {0x44}},
	{0x6d, 1, {0x37}},
	{0x6e, 1, {0x23}},
	{0x6f, 1, {0x10}},
	{0x70, 1, {0x78}},
	{0x71, 1, {0x63}},
	{0x72, 1, {0x54}},
	{0x73, 1, {0x49}},
	{0x74, 1, {0x45}},
	{0x75, 1, {0x38}},
	{0x76, 1, {0x3d}},
	{0x77, 1, {0x28}},
	{0x78, 1, {0x43}},
	{0x79, 1, {0x41}},
	{0x7a, 1, {0x43}},
	{0x7b, 1, {0x62}},
	{0x7c, 1, {0x50}},
	{0x7d, 1, {0x57}},
	{0x7e, 1, {0x49}},
	{0x7f, 1, {0x44}},
	{0x80, 1, {0x37}},
	{0x81, 1, {0x23}},
	{0x82, 1, {0x10}},
	{0xe0, 1, {0x02}},
	{0x00, 1, {0x47}},
	{0x01, 1, {0x47}},
	{0x02, 1, {0x45}},
	{0x03, 1, {0x45}},
	{0x04, 1, {0x4b}},
	{0x05, 1, {0x4b}},
	{0x06, 1, {0x49}},
	{0x07, 1, {0x49}},
	{0x08, 1, {0x41}},
	{0x09, 1, {0x1f}},
	{0x0a, 1, {0x1f}},
	{0x0b, 1, {0x1f}},
	{0x0c, 1, {0x1f}},
	{0x0d, 1, {0x1f}},
	{0x0e, 1, {0x1f}},
	{0x0f, 1, {0x5f}},
	{0x10, 1, {0x5f}},
	{0x11, 1, {0x57}},
	{0x12, 1, {0x77}},
	{0x13, 1, {0x35}},
	{0x14, 1, {0x1f}},
	{0x15, 1, {0x1f}},
	{0x16, 1, {0x46}},
	{0x17, 1, {0x46}},
	{0x18, 1, {0x44}},
	{0x19, 1, {0x44}},
	{0x1a, 1, {0x4a}},
	{0x1b, 1, {0x4a}},
	{0x1c, 1, {0x48}},
	{0x1d, 1, {0x48}},
	{0x1e, 1, {0x40}},
	{0x1f, 1, {0x1f}},
	{0x20, 1, {0x1f}},
	{0x21, 1, {0x1f}},
	{0x22, 1, {0x1f}},
	{0x23, 1, {0x1f}},
	{0x24, 1, {0x1f}},
	{0x25, 1, {0x5f}},
	{0x26, 1, {0x5f}},
	{0x27, 1, {0x57}},
	{0x28, 1, {0x77}},
	{0x29, 1, {0x35}},
	{0x2a, 1, {0x1f}},
	{0x2b, 1, {0x1f}},
	{0x58, 1, {0x40}},
	{0x59, 1, {0x00}},
	{0x5a, 1, {0x00}},
	{0x5b, 1, {0x10}},
	{0x5c, 1, {0x06}},
	{0x5d, 1, {0x40}},
	{0x5e, 1, {0x01}},
	{0x5f, 1, {0x02}},
	{0x60, 1, {0x30}},
	{0x61, 1, {0x01}},
	{0x62, 1, {0x02}},
	{0x63, 1, {0x03}},
	{0x64, 1, {0x6b}},
	{0x65, 1, {0x05}},
	{0x66, 1, {0x0c}},
	{0x67, 1, {0x73}},
	{0x68, 1, {0x09}},
	{0x69, 1, {0x03}},
	{0x6a, 1, {0x56}},
	{0x6b, 1, {0x08}},
	{0x6c, 1, {0x00}},
	{0x6d, 1, {0x04}},
	{0x6e, 1, {0x04}},
	{0x6f, 1, {0x88}},
	{0x70, 1, {0x00}},
	{0x71, 1, {0x00}},
	{0x72, 1, {0x06}},
	{0x73, 1, {0x7b}},
	{0x74, 1, {0x00}},
	{0x75, 1, {0xf8}},
	{0x76, 1, {0x00}},
	{0x77, 1, {0xd5}},
	{0x78, 1, {0x2e}},
	{0x79, 1, {0x12}},
	{0x7a, 1, {0x03}},
	{0x7b, 1, {0x00}},
	{0x7c, 1, {0x00}},
	{0x7d, 1, {0x03}},
	{0x7e, 1, {0x7b}},
	{0xe0, 1, {0x04}},
	{0x00, 1, {0x0e}},
	{0x02, 1, {0xb3}},
	{0x09, 1, {0x60}},
	{0x0e, 1, {0x2a}},
	{0x36, 1, {0x59}},
	{0xe0, 1, {0x00}},
	{0x11, 0, {}},
	{REGFLAG_DELAY, 120, {}},
	{0x29, 0, {}},
	{REGFLAG_DELAY, 20, {}},
	{0x35, 1, {0x00}},
	{REGFLAG_END_OF_TABLE, 0x00, {}},
};

static void push_table(struct LCM_setting_table *table, unsigned int count,
		       unsigned char force_update)
{
	unsigned int i;

	for (i = 0; i < count; i++) {
		unsigned int cmd = table[i].cmd;

		switch (cmd) {
		case REGFLAG_DELAY:
			MDELAY(table[i].count);
			break;
		case REGFLAG_END_OF_TABLE:
			return;
		default:
			dsi_set_cmdq_V2(cmd, table[i].count,
					table[i].para_list, force_update);
			break;
		}
	}
}

static void lcm_set_util_funcs(const struct LCM_UTIL_FUNCS *util)
{
	memcpy(&lcm_util, util, sizeof(struct LCM_UTIL_FUNCS));
}

static void lcm_get_params(struct LCM_PARAMS *params)
{
	memset(params, 0, sizeof(struct LCM_PARAMS));

	params->type = LCM_TYPE_DSI;
	params->width = FRAME_WIDTH;
	params->height = FRAME_HEIGHT;
	params->physical_width = PHYSICAL_WIDTH;
	params->physical_height = PHYSICAL_HEIGHT;

	params->dsi.mode = SYNC_PULSE_VDO_MODE;
	params->dsi.LANE_NUM = LCM_FOUR_LANE;
	params->dsi.data_format.color_order = LCM_COLOR_ORDER_RGB;
	params->dsi.data_format.trans_seq = LCM_DSI_TRANS_SEQ_MSB_FIRST;
	params->dsi.data_format.padding = LCM_DSI_PADDING_ON_LSB;
	params->dsi.data_format.format = LCM_DSI_FORMAT_RGB888;
	params->dsi.intermediat_buffer_num = 2;

	params->dsi.PS = LCM_PACKED_PS_24BIT_RGB888;
	params->dsi.word_count = FRAME_WIDTH * 3;

	params->dsi.vertical_sync_active = 4;
	params->dsi.vertical_backporch = 12;
	params->dsi.vertical_frontporch = 30;
	params->dsi.vertical_active_line = FRAME_HEIGHT;

	params->dsi.horizontal_sync_active = 20;
	params->dsi.horizontal_backporch = 20;
	params->dsi.horizontal_frontporch = 40;
	params->dsi.horizontal_active_pixel = FRAME_WIDTH;

	params->dsi.PLL_CLOCK = 240;
}

static void lcm_init(void)
{
	pr_info("[LCM] %s: jd9365_dy080018_iwxim31a_a1_wxga_boe8\n", __func__);
	lcm_init_gpios();

	lcm_set_gpio(gpio_rst, 0);
	lcm_set_gpio(gpio_stby, 0);
	lcm_set_gpio(gpio_pwr33, 0);
	lcm_set_gpio(gpio_pwr18, 0);
	MDELAY(30);

	lcm_set_gpio(gpio_pwr18, 1);
	MDELAY(10);

	lcm_set_gpio(gpio_pwr33, 1);
	MDELAY(30);

	lcm_set_gpio(gpio_stby, 1);
	MDELAY(10);

	lcm_set_gpio(gpio_rst, 1);
	MDELAY(5);
	lcm_set_gpio(gpio_rst, 0);
	MDELAY(10);
	lcm_set_gpio(gpio_rst, 1);
	MDELAY(120);

	push_table(lcm_initialization_setting,
		   ARRAY_SIZE(lcm_initialization_setting), 1);
}

static void lcm_suspend(void)
{
	unsigned int data_array[16];

	pr_info("[LCM] %s: jd9365_dy080018_iwxim31a_a1_wxga_boe8\n", __func__);
	lcm_init_gpios();

	data_array[0] = 0x00280500;
	dsi_set_cmdq(data_array, 1, 1);
	MDELAY(20);

	data_array[0] = 0x00100500;
	dsi_set_cmdq(data_array, 1, 1);
	MDELAY(100);

	lcm_set_gpio(gpio_rst, 0);
	MDELAY(10);
	lcm_set_gpio(gpio_stby, 0);
	MDELAY(20);
	lcm_set_gpio(gpio_pwr33, 0);
	MDELAY(20);
	lcm_set_gpio(gpio_pwr18, 0);
	MDELAY(20);
}

static void lcm_resume(void)
{
	lcm_init();
}

static unsigned int lcm_compare_id(void)
{
	return 1;
}

struct LCM_DRIVER jd9365_dy080018_iwxim31a_a1_wxga_boe8_lcm_drv = {
	.name = "jd9365_dy080018_iwxim31a_a1_wxga_boe8",
	.set_util_funcs = lcm_set_util_funcs,
	.get_params = lcm_get_params,
	.init = lcm_init,
	.suspend = lcm_suspend,
	.resume = lcm_resume,
	.compare_id = lcm_compare_id,
};
