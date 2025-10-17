#include "app_mpu6050.h"
#include "my_i2c.h"
#include <math.h>
#include "qmath.h"
#include "FreeRTOS.h"
#include "task.h"
#include <stdio.h>
#include <string.h>

extern I2C_HandleTypeDef hi2c1; // 声明I2C句柄
extern UART_HandleTypeDef huart2; // 声明UART句柄

static float ax,ay,az; // 加速度计的结果，单位g
static float temperature; // 温度计的结果，单位摄氏度
static float gx,gy,gz; // 角速度，单位 °/s

static float yaw,pitch,roll; // 欧拉角，单位 °

static void reg_write(uint8_t reg, uint8_t value);
static uint8_t reg_read(uint8_t reg);

void App_MPU6050_Init(void)
{

	// 2.设置MPU6050的参数
	reg_write(0x6b,0x80); // 复位
	// 等待100ms
	HAL_Delay(100);
	// vTaskDelay(pdMS_TO_TICKS(100));

	reg_write(0x6b,0x00); // 关闭睡眠模式

	reg_write(0x1b,0x18); // 陀螺仪量程，+-2000度/s
	reg_write(0x1c,0x00); // 加速度计量程，+-2g
	
}

/// @brief MPU6050的进程函数
/// @param  
void App_MPU6050_Proc(void)
{
	App_MPU6050_Update();
	// 通过陀螺仪的测量结果计算欧拉角
	// 单独用陀螺仪计算会有漂移
	float yaw_g = yaw + gz * 0.005;
	float pitch_g = pitch + gx * 0.005;
	float roll_g = roll - gy * 0.005;

	// 通过加速度计解算欧拉角
	// 单独使用有噪声
	// float yaw_a = 0.0f;
	float pitch_a = qatan2(ay,az) / 3.1415927f * 180.0f;
	float roll_a = qatan2(ax,az) / 3.1415927f * 180.0f;

	// 互补融合
	yaw = yaw_g;
	pitch = 0.95238 * pitch_g + (1-0.95238) * pitch_a;
	roll = 0.95238 * roll_g + (1-0.95238) * roll_a;
          
	char msg[100];
	sprintf(msg,"%f,%f,%f,%f,%f,%f,%f,%f,%f,%f\n", ax, ay, az, temperature, gx, gy, gz,yaw,pitch,roll);
	// char msg[10] = {ax * 100};
	// char msg[10] = "xxx\r\n";
	// printf("aaaa\r\n");
	// printf(msg);

	HAL_UART_Transmit(&huart2,(uint8_t *)msg,strlen(msg),HAL_MAX_DELAY);

}

/// @brief 更新MPU6050的值
/// @param  
void App_MPU6050_Update(void)
{
	int16_t ax_raw = (int16_t)(( reg_read(0x3b) << 8 ) + reg_read(0x3c)); // ax的原始数据
	int16_t ay_raw = (int16_t)(( reg_read(0x3d) << 8 ) + reg_read(0x3e)); // ay的原始数据
	int16_t az_raw = (int16_t)(( reg_read(0x3f) << 8 ) + reg_read(0x40)); // az的原始数据

	ax = ax_raw * 6.1035e-5f;
	ay = ay_raw * 6.1035e-5f;
	az = az_raw * 6.1035e-5f;

	int16_t temperature_raw = (int16_t)(( reg_read(0x41) << 8 ) + reg_read(0x42)); // 温度计的原始数据
	temperature = temperature_raw / 340 + 36.53f;
	
	int16_t gx_raw = (int16_t)(( reg_read(0x43) << 8 ) + reg_read(0x44)); // gx的原始数据
	int16_t gy_raw = (int16_t)(( reg_read(0x45) << 8 ) + reg_read(0x46)); // gy的原始数据
	int16_t gz_raw = (int16_t)(( reg_read(0x47) << 8 ) + reg_read(0x48)); // gz的原始数据

	gx = gx_raw * 6.1035e-2f;
	gy = gy_raw * 6.1035e-2f;
	gz = gz_raw * 6.1035e-2f;	
}

float App_MPU6050_GetAx(void)
{
	return ax;
}

float App_MPU6050_GetAy(void)
{
	return ay;
}

float App_MPU6050_GetAz(void)
{
	return az;
}

float App_MPU6050_GetTemperature(void)
{
	return temperature;
}

float App_MPU6050_GetGx(void)
{
	return gx;
}

float App_MPU6050_GetGy(void)
{
	return gy;
}

float App_MPU6050_GetGz(void)
{
	return gz;
}

float App_MPU6050_GetYaw(void)
{
	return yaw;
}

float App_MPU6050_GetPitch(void)
{
	return pitch;
}

float App_MPU6050_GetRoll(void)
{
	return roll;
}




// 简介: 向寄存器写值
// 参数 reg - 要写入的寄存器的地址
// 参数 value - 要写入的值
static void reg_write(uint8_t reg, uint8_t value)
{
	uint8_t bytesToSend[] = {reg,value};
	My_I2C_SendBytes(&hi2c1,0xd0,bytesToSend,2);
}


// 简介: 读取寄存器的值
// 参数 reg - 要读取的寄存器的地址
// 返回值: 表示读取到的值
static uint8_t reg_read(uint8_t reg)
{
	My_I2C_SendBytes(&hi2c1,0Xd0,&reg,1); // 发送寄存器的地址

	uint8_t regValue;

	My_I2C_ReceiveBytes(&hi2c1,0xd0,&regValue,1); // 读取一个字节

	return regValue;

}
