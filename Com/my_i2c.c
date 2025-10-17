#include "my_i2c.h"

#define I2C_TIMEOUT 100   // 超时时间，单位ms

/**
  * @brief  向I2C从机写入多个字节
  * @param  hi2c: I2C句柄（例如 &hi2c1）
  * @param  Addr: 从机7位地址（左对齐的旧写法Addr>>1即可）
  * @param  pData: 数据缓冲区
  * @param  Size: 字节数
  * @retval 0 成功；-1 寻址失败；-2 数据拒收
  */
int My_I2C_SendBytes(I2C_HandleTypeDef *hi2c, uint8_t Addr, const uint8_t *pData, uint16_t Size)
{
    if (HAL_I2C_Master_Transmit(hi2c, Addr & 0xFE, (uint8_t*)pData, Size, I2C_TIMEOUT) == HAL_OK)
        return 0;
    else if (hi2c->ErrorCode == HAL_I2C_ERROR_AF)
        return -2;
    else
        return -1;
}

/**
  * @brief  从I2C从机读取多个字节
  * @param  hi2c: I2C句柄
  * @param  Addr: 从机7位地址
  * @param  pBuffer: 接收缓冲区
  * @param  Size: 字节数
  * @retval 0 成功；-1 寻址失败
  */
int My_I2C_ReceiveBytes(I2C_HandleTypeDef *hi2c, uint8_t Addr, uint8_t *pBuffer, uint16_t Size)
{
    if (HAL_I2C_Master_Receive(hi2c, Addr | 0x01, pBuffer, Size, I2C_TIMEOUT) == HAL_OK)
        return 0;
    else
        return -1;
}

/**
  * @brief  从寄存器读取多个字节
  * @param  hi2c: I2C句柄
  * @param  Addr: 从机7位地址
  * @param  Reg: 寄存器地址
  * @param  pBuffer: 接收缓冲区
  * @param  Size: 字节数
  * @retval 0 成功；-1 寻址失败
  */
int My_I2C_RegReadBytes(I2C_HandleTypeDef *hi2c, uint8_t Addr, uint8_t Reg, uint8_t *pBuffer, uint16_t Size)
{
    if (HAL_I2C_Mem_Read(hi2c, Addr, Reg, I2C_MEMADD_SIZE_8BIT, pBuffer, Size, I2C_TIMEOUT) == HAL_OK)
        return 0;
    else
        return -1;
}

/**
  * @brief  向寄存器写入多个字节
  * @param  hi2c: I2C句柄
  * @param  Addr: 从机7位地址
  * @param  Reg: 寄存器地址
  * @param  pData: 数据缓冲区
  * @param  Size: 字节数
  * @retval 0 成功；-1 寻址失败；-2 数据拒收
  */
int My_I2C_MemWriteBytes(I2C_HandleTypeDef *hi2c, uint8_t Addr, uint8_t Reg, const uint8_t *pData, uint16_t Size)
{
    HAL_StatusTypeDef status = HAL_I2C_Mem_Write(hi2c, Addr, Reg, I2C_MEMADD_SIZE_8BIT, (uint8_t*)pData, Size, I2C_TIMEOUT);

    if (status == HAL_OK)
        return 0;
    else if (hi2c->ErrorCode == HAL_I2C_ERROR_AF)
        return -2;
    else
        return -1;
}
