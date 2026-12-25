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

#define APP_MAGIC 0xABCDEFABU
typedef void (*pFunction)(void);

void JumpToApplication(void)
{
    uint32_t appStack = *(volatile uint32_t *)APP_START_ADDR;
    uint32_t appResetHandler = *(volatile uint32_t *)(APP_START_ADDR + 4U);

    if ((appResetHandler & 1U) == 0U)
    {
        return;
    }

    pFunction appEntry = (pFunction)appResetHandler;

    __disable_irq();

    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL = 0;

    SCB->VTOR = APP_START_ADDR;
    __DSB();
    __ISB();

    __set_MSP(appStack);

    appEntry();
}

int bootloader_is_app_valid(void)
{
    const app_header_t *app_hdr = (const app_header_t *)APP_HEADER_START;

    /* 1. Magic */
    if (app_hdr->magic != APP_MAGIC)
        return 1;

    /* 2. Reset handler sanity + Thumb bit */
    uint32_t reset_handler = *(const volatile uint32_t *)(APP_START_ADDR + 4U);
    if (((reset_handler & 0xFF000000U) != 0x08000000U) || ((reset_handler & 1U) == 0U))
        return 2;

    /* 3. Size sanity */
    if (app_hdr->size == 0U || app_hdr->size > APP_MAX_SIZE)
        return 3;

    /* 4. CRC check */
    uint32_t calc_crc = crc32((const uint8_t *)APP_START_ADDR, app_hdr->size);
    if (calc_crc != app_hdr->crc)
        return 4;

    return 0; // VALID
}
