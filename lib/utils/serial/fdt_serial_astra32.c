/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 2026 Manu S Pillai <manupillai308@gmail.com>
 */

#include <sbi_utils/fdt/fdt_helper.h>
#include <sbi_utils/serial/fdt_serial.h>
#include <sbi_utils/serial/astra32-uart.h>

static int serial_astra32_init(const void *fdt, int nodeoff,
			       const struct fdt_match *match)
{
	int rc;
	struct platform_uart_data uart = { 0 };

	rc = fdt_parse_uart_node(fdt, nodeoff, &uart);
	if (rc)
		return rc;

	return astra32_uart_init(uart.addr);
}

static const struct fdt_match serial_astra32_match[] = {
	{ .compatible = "manuspillai,astra32-uart" },
	{},
};

const struct fdt_driver fdt_serial_astra32 = { .match_table =
						       serial_astra32_match,
					       .init = serial_astra32_init };
