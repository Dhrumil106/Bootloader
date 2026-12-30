#include "main.h"
#include "bl_uart.h"
#include "APP_header.h"
#include "flash_layout.h"
#include "flash_operations.h"

#define ACK   0x79
#define NACK  0x1F

extern UART_HandleTypeDef huart1;

static void send_reply(uint8_t value)
{
    HAL_UART_Transmit(&huart1, &value, 1, 100);
}

int receive_update(void)   // 0 = success
{
    uint32_t chunk[64];
    uint32_t size = 0;
    uint32_t offset = 0;

    __HAL_UART_CLEAR_OREFLAG(&huart1);   // discard any old overrun

    // 1. receive the file size
    if (HAL_UART_Receive(&huart1, (uint8_t *)&size, sizeof(size), 30000) != HAL_OK)
    {
        return 1;
    }

    // 2. reject a bad size
    if (size <= sizeof(app_header_t) ||
        size > STAGE_MAX + sizeof(app_header_t) ||
        size % 4 != 0)
    {
        send_reply(NACK);
        return 1;
    }

    // 3. erase staging
    if (flash_erase_sector(FLASH_SECTOR_6, 2) != HAL_OK)
    {
        send_reply(NACK);
        return 1;
    }
    send_reply(ACK);

    // 4. receive and write the file
    while (offset < size)
    {
        uint32_t len = size - offset;
        if (len > sizeof(chunk))
        {
            len = sizeof(chunk);
        }

        if (HAL_UART_Receive(&huart1, (uint8_t *)chunk, len, 5000) != HAL_OK ||
            flash_write_words(STAGE_ADDR + offset, chunk, len / 4) != HAL_OK)
        {
            send_reply(NACK);
            return 1;
        }

        offset += len;
        send_reply(ACK);
    }

    return 0;
}

