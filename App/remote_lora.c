#include "remote_lora.h"
#include "command.h"
#include "main.h"
//#include "motor.h"
//#include "robot.h"
#include "string.h"
#include <stdio.h>



extern UART_HandleTypeDef huart2;

uint8_t g_LoraDataBuf[LORA_DATA_BUF_LEN];

ParseLoraPacket_t g_ParseLoraPacket = {0};

static uint8_t Lora_Checksum(uint8_t *buf, uint8_t len)
{
    uint8_t sum = 0;
    for (uint16_t i = 0; i < len - 1; i++)
    {
        sum += buf[i];
    }
    return sum;
}

void Lora_ParsePacket(uint8_t *buf)
{
    uint8_t cmd = buf[LORA_DATA_FRAME_ID_INDEX];
    switch (cmd)
    {
    case LORA_DATA_FRAME_ID: // 控制
    {
        // 赋值全局变量
        memcpy(&g_ParseLoraPacket, command, command[LORA_DATA_FRAME_LEN_INDEX]);
        // 转换大小端
        // pkt.speed = (pkt.speed >> 8) | (pkt.speed << 8);
        // 检测字节序：如果低字节为0且高字节不为0，可能是大端序
        if ((g_ParseLoraPacket.speed & 0xFF) == 0 && (g_ParseLoraPacket.speed >> 8) != 0)
        {
            // 大端序 → 小端序转换
            g_ParseLoraPacket.speed = (g_ParseLoraPacket.speed >> 8) | (g_ParseLoraPacket.speed << 8);
        }
        printf("head = %02X, len = %d, id = %02X, dir = %d, speed = %d, checksum = %02X\r\n",
               g_ParseLoraPacket.head1, g_ParseLoraPacket.len, g_ParseLoraPacket.id,
               g_ParseLoraPacket.dir, g_ParseLoraPacket.speed, g_ParseLoraPacket.checksum);
        break;
    }
    case LORA_HB_FRAME_ID: // 心跳
        printf("Heartbeat\r\n");
        break;
    case LORA_EST_FRAME_ID: // 急停
        printf("EST\r\n");
        break;
    default:
        printf("Unknown cmd: %02X\r\n", cmd);
        break;
    }
}

void Lora_Init(void)
{
    HAL_UARTEx_ReceiveToIdle_DMA(&huart2, g_LoraDataBuf, sizeof(g_LoraDataBuf));
}

uint8_t LORA_CheckPacket(uint8_t *buf)
{
    // 判断包头
    if (buf[LORA_DATA_FRAME_HEAD_INDEX] != LORA_DATA_FRAME_HEAD)
        return 0;

    // 判断包长度
    uint8_t len = buf[LORA_DATA_FRAME_LEN_INDEX];
    if (len != LORA_DATA_FRAME_LEN)
        return 0;

    // 判断包id
    if (buf[LORA_DATA_FRAME_ID_INDEX] != LORA_DATA_FRAME_ID)
        return 0;

    // 校验和
    uint8_t checksum = Lora_Checksum(buf, len);
    if (checksum != buf[LORA_DATA_FRAME_CHECKSUM_INDEX])
        return 0;

    return 1;
}





