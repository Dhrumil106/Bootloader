/*
 * bl_ota.h
 *
 *  Created on: Dec 24, 2026
 *      Author: dhrum
 */

#ifndef INC_BL_OTA_H_
#define INC_BL_OTA_H_

int check_ota_request (void);
void clear_ota_flag(void);
int ota_install_staged(void);


#endif /* INC_BL_OTA_H_ */
