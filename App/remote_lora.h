#ifndef __CLIMBER__LORA_REMOTE_H__
#define __CLIMBER__LORA_REMOTE_H__

// #include "cmsis_os.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "command.h"



#define LORA_DATA_FRAME_HEAD 0xAA
#define LORA_DATA_FRAME_LEN 0x07
#define LORA_DATA_FRAME_ID 0x01 // 数据帧ID
#define LORA_HB_FRAME_ID 0x02   // 心跳帧ID
#define LORA_EST_FRAME_ID 0x03  // 急停帧ID

#define LORA_DATA_FRAME_HEAD_INDEX 0
#define LORA_DATA_FRAME_LEN_INDEX 1
#define LORA_DATA_FRAME_ID_INDEX 2
#define LORA_DATA_FRAME_DIR_INDEX 3
#define LORA_DATA_FRAME_SPEED_H_INDEX 4 // 速度高字节
#define LORA_DATA_FRAME_SPEED_L_INDEX 5 // 速度低字节
#define LORA_DATA_FRAME_CHECKSUM_INDEX 6
// LORA接收缓冲区长度
#define LORA_DATA_BUF_LEN 16

// 遥控方向枚举
typedef enum
{
    REMOTE_NONE = 0,
    REMOTE_FORWARD,
    REMOTE_BACKWARD,
    REMOTE_LEFT,
    REMOTE_RIGHT,
    REMOTE_STOP,
} Remote_Dir;

// 解析后的LORA数据包结构体
typedef struct
{
    uint8_t head1;
    uint8_t len;
    uint8_t id;
    Remote_Dir dir;
    uint16_t speed;
    uint8_t checksum;
} __attribute__((packed)) ParseLoraPacket_t;

// LORA接收缓冲区
extern uint8_t g_LoraDataBuf[LORA_DATA_BUF_LEN];

// LORA接收缓冲区队列句柄
// extern osMessageQueueId_t LoraDataQueueHandle;

// 全局变量，存储解析后的LORA数据包
extern ParseLoraPacket_t g_ParseLoraPacket;


// 初始化
void Lora_Init(void);

// 处理数据任务
void StartLoraDataProcessTask(void *argument);

// 读取指令任务
void StartReadCommandTask(void *argument);




// 检查LORA数据包
uint8_t LORA_CheckPacket(uint8_t *buf);

// 解析数据包
void Lora_ParsePacket(uint8_t *buf);


#endif //__CLIMBER__LORA_REMOTE_H__
