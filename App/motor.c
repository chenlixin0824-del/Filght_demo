#include "motor.h"
#include "remote_lora.h"
#define CLAMP(value, min, max)  ((value) < (min) ? (min) : ((value) > (max) ? (max) : (value)))


Motor_t g_motor[4] = {0};


typedef struct {
    GPIO_TypeDef *port;
    uint16_t pin;
    uint32_t channel;
} MotorConfig_t;

static const MotorConfig_t motor_cfg[4] = {
    {M_DIR_LF_GPIO_Port, M_DIR_LF_Pin, CHANNEL_LF},
    {M_DIR_LB_GPIO_Port, M_DIR_LB_Pin, CHANNEL_LB},
    {M_DIR_RF_GPIO_Port, M_DIR_RF_Pin, CHANNEL_RF},
    {M_DIR_RB_GPIO_Port, M_DIR_RB_Pin, CHANNEL_RB}
};

void Motor_Init(void)
{
    for (int i = 0; i < 4; ++i)
    {
        g_motor[i].dirPort = motor_cfg[i].port;
        g_motor[i].dirPin = motor_cfg[i].pin;
        g_motor[i].pwmTim = &M_PWM_TIM;
        g_motor[i].pwmChannel = motor_cfg[i].channel;
        g_motor[i].dir = M_DIR_F;
        g_motor[i].targetSpeed = 0.0f;
        g_motor[i].targetPwm = 0.0f;
        g_motor[i].currentSpeed = 0.0f;
        g_motor[i].currentPwm = 0.0f;
        HAL_TIM_PWM_Start(g_motor[i].pwmTim, g_motor[i].pwmChannel);
    }
}

static inline float map_speed_to_pwm(float speed)
{
    speed = CLAMP(speed, M_MIN_SPEED, M_MAX_SPEED);
    float pwm = (speed / M_MAX_SPEED) * M_MAX_PWM;
    return CLAMP(pwm, M_MIN_PWM, M_MAX_PWM);
}

void Motor_SetSpeed(Motor_t *motor, float speed)
{
    float pwm = map_speed_to_pwm(speed);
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
    float baseSpeed = (float)g_ParseLoraPacket.speed;
    Remote_Dir dir = g_ParseLoraPacket.dir;

    float LF_speed = 0.0f, LB_speed = 0.0f, RF_speed = 0.0f, RB_speed = 0.0f;
    MotorDir_t LF_dir = M_DIR_F, LB_dir = M_DIR_F, RF_dir = M_DIR_F, RB_dir = M_DIR_F;

    switch (dir)
    {
    case REMOTE_FORWARD:
        LF_speed = LB_speed = RF_speed = RB_speed = baseSpeed;
        LF_dir = LB_dir = RF_dir = RB_dir = M_DIR_F;
        break;

    case REMOTE_BACKWARD:
        LF_speed = LB_speed = RF_speed = RB_speed = baseSpeed;
        LF_dir = LB_dir = RF_dir = RB_dir = M_DIR_B;
        break;

    case REMOTE_LEFT:
        LF_speed = LB_speed = baseSpeed + TURN_SPEED_OFFSET;
        RF_speed = RB_speed = baseSpeed;
        LF_dir = LB_dir = RF_dir = RB_dir = M_DIR_F;
        break;

    case REMOTE_RIGHT:
        LF_speed = LB_speed = baseSpeed;
        RF_speed = RB_speed = baseSpeed + TURN_SPEED_OFFSET;
        LF_dir = LB_dir = RF_dir = RB_dir = M_DIR_F;
        break;

    case REMOTE_NONE:
    case REMOTE_STOP:
    default:
        LF_speed = LB_speed = RF_speed = RB_speed = 0.0f;
        LF_dir = LB_dir = RF_dir = RB_dir = M_DIR_F;
        break;
    }

    g_motor[M_LF_INDEX].dir = LF_dir;
    g_motor[M_LF_INDEX].targetSpeed = LF_speed;

    g_motor[M_LB_INDEX].dir = LB_dir;
    g_motor[M_LB_INDEX].targetSpeed = LB_speed;

    g_motor[M_RF_INDEX].dir = RF_dir;
    g_motor[M_RF_INDEX].targetSpeed = RF_speed;

    g_motor[M_RB_INDEX].dir = RB_dir;
    g_motor[M_RB_INDEX].targetSpeed = RB_speed;
}


void Set_MotorsControl(void)
{
    for (int i = 0; i < 4; ++i) {
        Motor_SetDir(&g_motor[i], g_motor[i].dir);
        Motor_SetSpeed(&g_motor[i], g_motor[i].targetSpeed);
    }
}
