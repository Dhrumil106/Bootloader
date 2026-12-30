/*
 * flash_layout.h
 *
 *  Created on: Dec 23, 2026
 *      Author: dhrum
 */

#ifndef INC_FLASH_LAYOUT_H_
#define INC_FLASH_LAYOUT_H_

#define BL_START_ADDR		0x08000000 // 32KB

#define APP_HEADER_START	0x08008000 // 16KB

#define APP_START_ADDR 		0x0800C000 // 464KB

#define APP_MAX_SIZE		(208U * 1024U)

#define STAGE_ADDR   0x08040000U

#define STAGE_MAX    (208U * 1024U)

#endif /* INC_FLASH_LAYOUT_H_ */
