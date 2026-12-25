/*
 * bl_ota.c
 *
 *  Created on: Dec 24, 2026
 *      Author: dhrum
 */

#include "flash_layout.h"
#include "main.h"
#include "flash_operations.h"
#include "bl_ota.h"

#define OTA_FLAG_START  1U
#define OTA_FLAG_CLEAR  0U

static uint32_t flash_buffer[5];

int check_ota_request(void)
{
    flash_read_sector(APP_HEADER_START, flash_buffer);
    if (flash_buffer[0] == OTA_FLAG_START)
    {
        return 0;
    }
    return 1;
}

void clear_ota_flag(void)
{
    flash_read_sector(APP_HEADER_START, flash_buffer);
    flash_buffer[0] = OTA_FLAG_CLEAR;

    if (flash_erase_sector(FLASH_SECTOR_2, 1) == HAL_OK)
    {
        (void)flash_write_words(APP_HEADER_START, flash_buffer, 5);
    }
}
