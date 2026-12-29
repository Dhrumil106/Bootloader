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
#include "APP_header.h"
#include "crc32.h"

#define OTA_FLAG_START  1U
#define OTA_FLAG_CLEAR  0U

static uint32_t flash_buffer[5];

#define STAGE_ADDR  0x08040000U
#define STAGE_MAX   (208U * 1024U)   // app sectors 3-5



int ota_install_staged(void)
{
	const app_header_t *info = (app_header_t *) STAGE_ADDR;
	const uint8_t *image = (const uint8_t *)(STAGE_ADDR + sizeof(app_header_t));


	if(0xABCDEFAB != info->magic)
	{
		return 1;
	}

	if(info->size < 0 || info->size > STAGE_MAX || info->size % 4 != 0)
	{
		return 1;
	}

	if(crc32(image, info->size) != info->crc)
	{
		return 1;
	}

	if (flash_erase_sector(FLASH_SECTOR_2, 1) != HAL_OK) return 1;  // header first
	if (flash_erase_sector(FLASH_SECTOR_3, 3) != HAL_OK) return 1;  // then sectors 3, 4, 5

	if (flash_write_words(APP_START_ADDR, (const uint32_t *)image, info->size / 4) != HAL_OK) return 1;

	if (crc32((const uint8_t *)APP_START_ADDR, info->size) != info->crc) return 1;  // check the copy

	app_header_t hdr = *info;   // RAM copy of the staged header
	hdr.ota_flag = 0;

	if (flash_write_words(APP_HEADER_START, (const uint32_t *)&hdr, 5) != HAL_OK) return 1;
	return 0;                                // done

}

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


