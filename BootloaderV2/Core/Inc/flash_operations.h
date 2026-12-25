/*
 * flash_operations.h
 *
 *  Created on: Dec 24, 2026
 *      Author: dhrum
 */

#ifndef INC_FLASH_OPERATIONS_H_
#define INC_FLASH_OPERATIONS_H_

void flash_read_sector(uint32_t sector_start_sector, uint32_t *buffer);
HAL_StatusTypeDef flash_erase_sector(uint32_t sector, uint32_t nb_sectors);
void flash_write_sector(uint32_t sector_start_sector, uint32_t *buffer);

#endif /* INC_FLASH_OPERATIONS_H_ */
