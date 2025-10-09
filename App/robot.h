#ifndef __CLIMBER__ROBOT_H__
#define __CLIMBER__ROBOT_H__
#include "main.h"
#include "remote_lora.h"


typedef enum
{
    ROBOT_NONE = 0,
    ROBOT_FORWARD,
    ROBOT_BACKWARD,
    ROBOT_LEFT,
    ROBOT_RIGHT,
    ROBOT_STOP,
} Robot_Dir;

// 机器人消息结构体
typedef struct
{
    Robot_Dir dir;       // 目标方向
    float speed;        // 目标速度
} RobotMsg_t;

// 机器人结构体
typedef struct
{
    Robot_Dir targetDir;       // 目标方向
    float targetSpeed;        // 目标速度
} Robot_t;

extern Robot_t g_robot;




#endif
