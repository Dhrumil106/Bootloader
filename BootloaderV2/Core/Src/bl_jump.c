/*
 * bl_jump.c
 *
 *  Created on: Dec 23, 2026
 *      Author: dhrum
 */

#include "main.h"
#include "bl_jump.h"
#include "flash_layout.h"
#include "APP_header.h"
#include "crc32.h"

#define APP_MAGIC 0xABCDEFAB
typedef void (*pFunction)(void);

void JumpToApplication(void)
{
	uint32_t appStack;
	uint32_t appResetHandler;
	pFunction appEntery;

	/* read application stack pointer */
	appStack = *(volatile uint32_t*)APP_START_ADDR;

	/* read reset handler address */
	appResetHandler = *(volatile uint32_t*)(APP_START_ADDR + 4);
	appEntery = (pFunction)appResetHandler;

	/* Disable Interrupt */
	__disable_irq();

	/* Stop systick */
	SysTick->CTRL = 0;
	SysTick->LOAD = 0;
	SysTick->VAL = 0;

	/* Set main stack pointer */
	__set_MSP(appStack);

	/* Jump to application reset handler */
	appEntery();
 }

int bootloader_is_app_valid(void)
{
	uint32_t HDR_ADDR = APP_HEADER_START;
	const app_header_t *app_hdr = (const app_header_t *)HDR_ADDR;

	/* Magic */
	if(app_hdr->magic != APP_MAGIC)
		return 1;

	/* 2. Reset handler sanity */
	uint32_t reset_handler = *(uint32_t *)(APP_START_ADDR + 4);
	if((reset_handler & 0xFF000000) != 0x08000000)
		return 4;

	/* 3. Size sanity */
	if (app_hdr->size == 0 || app_hdr->size > APP_MAX_SIZE)
		return 3;

	/* 4. CRC check */
	uint32_t calc_crc =
		crc32((const uint8_t *)APP_START_ADDR, app_hdr->size);

	if (calc_crc != app_hdr->crc)
		return 4;

	return 0;   // VALID
}
