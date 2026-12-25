/*
 * APP_header.h
 *
 *  Created on: Dec 23, 2026
 *      Author: dhrum
 */

#ifndef INC_APP_HEADER_H_
#define INC_APP_HEADER_H_

typedef struct
{
	uint32_t ota_flag;
	uint32_t magic;
	uint32_t size;	// Application size
	uint32_t crc;	// CRC32 of Application
	uint32_t version;
} app_header_t;

#endif /* INC_APP_HEADER_H_ */
