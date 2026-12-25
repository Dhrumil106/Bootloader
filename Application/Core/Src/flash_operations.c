/*
 * flash_operations.c
 *
 *  Created on: Dec 24, 2026
 *      Author: dhrum
 */


#include "main.h"
#include "flash_operations.h"

void flash_read_sector(uint32_t sector_start_addr, uint32_t *buffer)
{
    uint32_t *flash_ptr = (uint32_t *)sector_start_addr;

    for (uint32_t i = 0; i < 5; i++)
    {
    	buffer[i] = flash_ptr[i];
    }
}

HAL_StatusTypeDef flash_erase_sector(uint32_t sector, uint32_t nb_sectors)
{
    FLASH_EraseInitTypeDef erase = {0};
    uint32_t sector_error = 0;
    HAL_StatusTypeDef status;

    erase.TypeErase    = FLASH_TYPEERASE_SECTORS;
    erase.Sector       = sector;
    erase.NbSectors    = nb_sectors;
    erase.VoltageRange = FLASH_VOLTAGE_RANGE_3;

    HAL_FLASH_Unlock();
    status = HAL_FLASHEx_Erase(&erase, &sector_error);
    HAL_FLASH_Lock();

    return status;
}

void flash_write_sector(uint32_t sector_start_addr, uint32_t *buffer)
{
    uint32_t addr = sector_start_addr;

    for (uint32_t i = 0; i < 5; i++)
    {
        HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, addr, buffer[i]);
        addr += 4;
    }
}
