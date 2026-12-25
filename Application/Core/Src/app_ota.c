/*
 * app_ota.c
 *
 *  Created on: Dec 24, 2026
 *      Author: dhrum
 */

#include "flash_layout.h"
#include "main.h"
#include "app_ota.h"
#include "flash_operations.h"

#define OTA_FLAG_START  1U

static uint32_t flash_buffer[5];

void enable_ota_request(void)
{
    flash_read_sector(APP_HEADER_START, flash_buffer);

    /* Update only first word (ota_flag) */
    flash_buffer[0] = OTA_FLAG_START;

    if (flash_erase_sector(FLASH_SECTOR_2, 1) == HAL_OK)
    {
        (void)flash_write_words(APP_HEADER_START, flash_buffer, 5);
    }

    NVIC_SystemReset();
}
