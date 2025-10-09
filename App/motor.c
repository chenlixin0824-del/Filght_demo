#include "motor.h"
#include "remote_lora.h"

Motor_t g_motor[4] = {0};


void Motor_Init(void)
{
    g_motor[M_LF_INDEX] = (Motor_t){M_DIR_LF_GPIO_Port,
                                    M_DIR_LF_Pin,
                                    &M_PWM_TIM,
                                    CHANNEL_LF,
                                    M_DIR_B,
                                    0.0f,
                                    0.0f,
                                    0.0f,
                                    0.0f};
    g_motor[M_LB_INDEX] = (Motor_t){M_DIR_LB_GPIO_Port,
                                    M_DIR_LB_Pin,
                                    &M_PWM_TIM,
                                    CHANNEL_LB,
                                    M_DIR_B,
                                    0.0f,
                                    0.0f,
                                    0.0f,
                                    0.0f};
    g_motor[M_RF_INDEX] = (Motor_t){M_DIR_RF_GPIO_Port,
                                    M_DIR_RF_Pin,
                                    &M_PWM_TIM,
                                    CHANNEL_RF,
                                    M_DIR_B,
                                    0.0f,
                                    0.0f,
                                    0.0f,
                                    0.0f};
    g_motor[M_RB_INDEX] = (Motor_t){M_DIR_RB_GPIO_Port,
                                    M_DIR_RB_Pin,
                                    &M_PWM_TIM,
                                    CHANNEL_RB,
                                    M_DIR_B,
                                    0.0f,
                                    0.0f,
                                    0.0f,
                                    0.0f};

    // 启动电机PWM输出
    for (int i = 0; i < 4; i++)
    {
        HAL_TIM_PWM_Start(g_motor[i].pwmTim, g_motor[i].pwmChannel);
    }
}

void Motor_SetSpeed(Motor_t *motor, float speed)
{
    if (speed > M_MAX_SPEED)
        speed = M_MAX_SPEED;
    if (speed < M_MIN_SPEED)
        speed = M_MIN_SPEED;

    float pwm = (speed / M_MAX_SPEED) * M_MAX_PWM;
    if (pwm > M_MAX_PWM)
        pwm = M_MAX_PWM;
    if (pwm < M_MIN_PWM)
        pwm = M_MIN_PWM;

    __HAL_TIM_SET_COMPARE(motor->pwmTim, motor->pwmChannel, (uint32_t)pwm);

    motor->targetSpeed = speed;
    motor->targetPwm = pwm;
}

void Motor_SetDir(Motor_t *motor, MotorDir_t dir)
{
    HAL_GPIO_WritePin(motor->dirPort, motor->dirPin, (GPIO_PinState)dir);
    motor->dir = dir;
}

void Motor_Stop(Motor_t *motor)
{
    __HAL_TIM_SET_COMPARE(motor->pwmTim, motor->pwmChannel, 0);
    motor->targetSpeed = 0.0f;
    motor->targetPwm = 0.0f;
}

void Motors_SetSpeed(float *speeds)
{
    for (int i = 0; i < 4; i++)
    {
        Motor_SetSpeed(&g_motor[i], speeds[i]);
    }
}

void Motors_SetDir(MotorDir_t *dirs)
{
    for (int i = 0; i < 4; i++)
    {
        Motor_SetDir(&g_motor[i], dirs[i]);
    }
}


void Set_MotorsStatus(void)
{
    Remote_Dir dir = g_ParseLoraPacket.dir;
    switch (dir)
    {
    case REMOTE_NONE | REMOTE_STOP:
        g_motor[M_LF_INDEX].dir = M_DIR_F;
        g_motor[M_LF_INDEX].targetSpeed = 0.0f;
        g_motor[M_LB_INDEX].dir = M_DIR_F;
        g_motor[M_LB_INDEX].targetSpeed = 0.0f;
        g_motor[M_RF_INDEX].dir = M_DIR_F;
        g_motor[M_RF_INDEX].targetSpeed = 0.0f;
        g_motor[M_RB_INDEX].dir = M_DIR_F;
        g_motor[M_RB_INDEX].targetSpeed = 0.0f;
        break;
    case REMOTE_FORWARD:
        g_motor[M_LF_INDEX].dir = M_DIR_F;
        g_motor[M_LF_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed;
        g_motor[M_LB_INDEX].dir = M_DIR_F;
        g_motor[M_LB_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed;
        g_motor[M_RF_INDEX].dir = M_DIR_F;
        g_motor[M_RF_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed;
        g_motor[M_RB_INDEX].dir = M_DIR_F;
        g_motor[M_RB_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed;
        break;
    case REMOTE_BACKWARD:
        g_motor[M_LF_INDEX].dir = M_DIR_B;
        g_motor[M_LF_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed;
        g_motor[M_LB_INDEX].dir = M_DIR_B;
        g_motor[M_LB_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed;
        g_motor[M_RF_INDEX].dir = M_DIR_B;
        g_motor[M_RF_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed;
        g_motor[M_RB_INDEX].dir = M_DIR_B;
        g_motor[M_RB_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed;
        break;
    case REMOTE_LEFT:
        g_motor[M_LF_INDEX].dir = M_DIR_F;
        g_motor[M_LF_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed + TURN_SPEED_OFFSET;
        g_motor[M_LB_INDEX].dir = M_DIR_F;
        g_motor[M_LB_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed + TURN_SPEED_OFFSET;
        g_motor[M_RF_INDEX].dir = M_DIR_F;
        g_motor[M_RF_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed;
        g_motor[M_RB_INDEX].dir = M_DIR_F;
        g_motor[M_RB_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed;
        break;
    case REMOTE_RIGHT:
        g_motor[M_LF_INDEX].dir = M_DIR_F;
        g_motor[M_LF_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed;
        g_motor[M_LB_INDEX].dir = M_DIR_F;
        g_motor[M_LB_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed;
        g_motor[M_RF_INDEX].dir = M_DIR_F;
        g_motor[M_RF_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed + TURN_SPEED_OFFSET;
        g_motor[M_RB_INDEX].dir = M_DIR_F;
        g_motor[M_RB_INDEX].targetSpeed = (float)g_ParseLoraPacket.speed + TURN_SPEED_OFFSET;
        break;
    default:
        g_motor[M_LF_INDEX].dir = M_DIR_F;
        g_motor[M_LF_INDEX].targetSpeed = 0.0f;
        g_motor[M_LB_INDEX].dir = M_DIR_F;
        g_motor[M_LB_INDEX].targetSpeed = 0.0f;
        g_motor[M_RF_INDEX].dir = M_DIR_F;
        g_motor[M_RF_INDEX].targetSpeed = 0.0f;
        g_motor[M_RB_INDEX].dir = M_DIR_F;
        g_motor[M_RB_INDEX].targetSpeed = 0.0f;
        break;
    }
}

void Set_MotorsControl(void)
{
    for (int i = 0; i < 4; ++i) {
        Motor_SetDir(&g_motor[i], g_motor[i].dir);
        Motor_SetSpeed(&g_motor[i], g_motor[i].targetSpeed);
    }
}
