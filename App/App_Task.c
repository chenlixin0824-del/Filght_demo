#include "App_Task.h"
#include "remote_lora.h"
#include "robot.h"
#include "motor.h"
#include <stdio.h>

extern uint8_t init_flag;

TaskHandle_t start_task_handle;
#define START_TASK_STACK 128
#define START_TASK_PRIORITY 1
void App_Task_Start(void *pvParameters);


TaskHandle_t task_parse_lora_packet_handle;
#define TASK_parse_lora_packet_STACK 128
#define TASK_parse_lora_packet_PRIORITY 4
void App_Task_ParseLoraPacket(void *pvParameters);

TaskHandle_t task_set_robot_status_handle;
#define TASK_set_robot_status_STACK 128
#define TASK_set_robot_status_PRIORITY 2
void App_Task_SetRobotStatus(void *pvParameters);

TaskHandle_t task_set_motors_handle;
#define TASK_set_motors_STACK 128
#define TASK_set_motors_PRIORITY 3
void App_Task_SetMotors(void *pvParameters);

void App_Task_Init(void)
{
    /* 1、创建起始任务 */
    xTaskCreate(
        (TaskFunction_t)App_Task_Start,
        (char *)"App_Task_Start",
        (configSTACK_DEPTH_TYPE)START_TASK_STACK,
        (void *)NULL,
        (UBaseType_t)START_TASK_PRIORITY,
        (TaskHandle_t *)&start_task_handle);

    
    

    Lora_Init();

    Motor_Init();

    init_flag = 1;

    /* 2、启动调度器 */
    vTaskStartScheduler();
}



void App_Task_Start(void *pvParameters)
{
    taskENTER_CRITICAL();

    xTaskCreate(
        (TaskFunction_t)App_Task_ParseLoraPacket,
        (char *)"App_Task_ParseLoraPacket",
        (configSTACK_DEPTH_TYPE)TASK_parse_lora_packet_STACK,
        (void *)NULL,
        (UBaseType_t)TASK_parse_lora_packet_PRIORITY,
        (TaskHandle_t *)&task_parse_lora_packet_handle);        

    xTaskCreate(
        (TaskFunction_t)App_Task_SetRobotStatus,
        (char *)"App_Task_SetRobotStatus",
        (configSTACK_DEPTH_TYPE)TASK_set_robot_status_STACK,
        (void *)NULL,
        (UBaseType_t)TASK_set_robot_status_PRIORITY,
        (TaskHandle_t *)&task_set_robot_status_handle);      
        
    xTaskCreate(
        (TaskFunction_t)App_Task_SetMotors,
        (char *)"App_Task_SetMotors",
        (configSTACK_DEPTH_TYPE)TASK_set_motors_STACK,
        (void *)NULL,
        (UBaseType_t)TASK_set_motors_PRIORITY,
        (TaskHandle_t *)&task_set_motors_handle);             

    vTaskDelete(NULL);

    taskEXIT_CRITICAL();
}


void App_Task_ParseLoraPacket(void *argument){
    (void)argument;
    /* 获取当前时间 */
    TickType_t pxPreviousWakeTime = xTaskGetTickCount();
	uint8_t commandLength = 0;
    for(;;){
        // 1.获取完整数据包
        commandLength = Command_GetCommand(command);
        
        if (commandLength == 0)
        {
            vTaskDelayUntil(&pxPreviousWakeTime, 2);
            continue;
        }
        // 2.校验数据包
        uint8_t check = LORA_CheckPacket(command);
        if(!check){
            vTaskDelayUntil(&pxPreviousWakeTime, 2);
            continue;
        }

        // 3.解析数据包
        Lora_ParsePacket(command);

        vTaskDelayUntil(&pxPreviousWakeTime, 2);
    }
}


void App_Task_SetRobotStatus(void *argument)
{
    (void)argument;
    /* 获取当前时间 */
    TickType_t pxPreviousWakeTime = xTaskGetTickCount();
    for(;;)
    {
        g_robot.targetDir = (Robot_Dir)g_ParseLoraPacket.dir;
        g_robot.targetSpeed = (float)g_ParseLoraPacket.speed;

        // g_robot.targetDir = ROBOT_FORWARD;
        // g_robot.targetSpeed = 800.0f;

        // printf("Robot targetDir = %d, targetSpeed = %.2f\r\n", g_robot.targetDir, g_robot.targetSpeed);
        // printf("=================================================================lf_motor.dir = %d\r\n",g_motor[0].dir);
        vTaskDelayUntil(&pxPreviousWakeTime, 500);
    }
}


void App_Task_SetMotors(void *argument)
{
    (void)argument;
    /* 获取当前时间 */
    TickType_t pxPreviousWakeTime = xTaskGetTickCount();
    for (;;)
    {
        Set_MotorsStatus();
        // // 设置电机速度和方向
        Set_MotorsControl();
        vTaskDelayUntil(&pxPreviousWakeTime, 5);
    }
}

