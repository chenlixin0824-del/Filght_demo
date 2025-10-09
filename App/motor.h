#ifndef __CLIMBER__MOTOR_H__
#define __CLIMBER__MOTOR_H__
#include "main.h"
#include "tim.h"

#define M_LF_INDEX 0 // 左前
#define M_LB_INDEX 1 // 左后
#define M_RF_INDEX 2 // 右s前
#define M_RB_INDEX 3 // 右后

#define M_MAX_PWM 100.0// 最大PWM
#define M_MIN_PWM 0.0  // 最小PWM
#define M_MAX_SPEED 1500.0 // 最大速度
#define M_MIN_SPEED 0.0 // 最小速度

#define TURN_SPEED_OFFSET 100.0 // 转向偏差

#define M_PWM_TIM htim2
#define CHANNEL_LF TIM_CHANNEL_1
#define CHANNEL_LB TIM_CHANNEL_2
#define CHANNEL_RF TIM_CHANNEL_3
#define CHANNEL_RB TIM_CHANNEL_4


typedef GPIO_TypeDef *MotorDirPort; // 方向引脚端口
typedef uint16_t MotorDirPin; // 方向引脚
typedef TIM_HandleTypeDef *MotorPwmTim; // PWM定时器句柄
typedef uint32_t MotorPwmChannel; // PWM通道

// 电机方向
typedef enum
{
    M_DIR_F = GPIO_PIN_SET,   // 前进
    M_DIR_B = GPIO_PIN_RESET, // 后退
} MotorDir_t;

// 电机结构体
typedef struct
{
    MotorDirPort dirPort;   // 方向引脚端口
    MotorDirPin dirPin;     // 方向引脚
    MotorPwmTim pwmTim;     // PWM定时器句柄
    MotorPwmChannel pwmChannel; // PWM通道
    MotorDir_t dir;       // 当前方向
    float targetSpeed;        // 目标速度
    float targetPwm;          // 目标PWM
    float currentSpeed;         // 当前速度
    float currentPwm;           // 当前PWM
} Motor_t;

// 电机消息结构体
typedef struct
{
    MotorDir_t LF_dir;       // 目标方向-左前
    float LF_speed;        // 目标速度-左前
    MotorDir_t LB_dir;       // 目标方向-左后
    float LB_speed;        // 目标速度-左后
    MotorDir_t RF_dir;       // 目标方向-右前
    float RF_speed;        // 目标速度-右前
    MotorDir_t RB_dir;       // 目标方向-右后
    float RB_speed;        // 目标速度-右后
} MotorMsg_t;


// 电机数组
extern Motor_t g_motor[4];


void Motor_Init(void);

void Motor_SetSpeed(Motor_t *motor, float speed);

void Motor_SetDir(Motor_t *motor, MotorDir_t dir);

void Motor_Stop(Motor_t *motor);

void Motors_SetSpeed(float *speeds);

void Motors_SetDir(MotorDir_t *dirs);

void Motors_Stop(void);

void Set_Motors(float *targetSpeeds, MotorDir_t *targetDirs);

void Set_MotorsStatus(void);

void Set_MotorsControl(void);

#endif
