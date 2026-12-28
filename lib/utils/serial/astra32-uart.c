/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 2026 Manu S Pillai <manupillai308@gmail.com>
 */

#include <sbi/riscv_io.h>
#include <sbi/sbi_console.h>
#include <sbi/sbi_domain.h>
#include <sbi_utils/serial/astra32-uart.h>

#define UART_TXDATA 0x00u
#define UART_RXDATA 0x04u
#define UART_STATUS 0x08u
#define UART_CONTROL 0x0cu

#define UART_TX_READY 0x1u
#define UART_RX_AVAILABLE 0x2u
#define UART_REG_SIZE 0x10u

static volatile char *uart_base;

static void astra32_uart_putc(char ch)
{
	while ((readb(uart_base + UART_STATUS) & UART_TX_READY) == 0u)
		;
	writeb(ch, uart_base + UART_TXDATA);
}

static int astra32_uart_getc(void)
{
	if ((readb(uart_base + UART_STATUS) & UART_RX_AVAILABLE))
		return readb(uart_base + UART_RXDATA);
	return -1;
}

static struct sbi_console_device astra32_console = {
	.name	      = "astra32_uart",
	.console_getc = astra32_uart_getc,
	.console_putc = astra32_uart_putc
};

int astra32_uart_init(unsigned long base)
{
	uart_base = (volatile char *)base;

	// disable irq
	writeb(0, uart_base + UART_CONTROL);
	sbi_console_set_device(&astra32_console);

	return sbi_domain_root_add_memrange(
		base, UART_REG_SIZE, UART_REG_SIZE,
		(SBI_DOMAIN_MEMREGION_MMIO |
		 SBI_DOMAIN_MEMREGION_SHARED_SURW_MRW));
}