#ifndef __MY_I2C_H__
#define __MY_I2C_H__

#include "main.h"

//int My_I2C_SendBytes(I2C_TypeDef *I2Cx, uint8_t Addr, const uint8_t *pData, uint16_t Size);
//int My_I2C_ReceiveBytes(I2C_TypeDef *I2Cx, uint8_t Addr, uint8_t *pBuffer, uint16_t Size);
//int My_I2C_RegReadBytes(I2C_TypeDef *I2Cx, uint8_t Addr, uint8_t Reg, uint8_t *pBuffer, uint16_t Size);
//int My_I2C_RegWriteBytes(I2C_TypeDef *I2Cx, uint8_t Addr, uint8_t Reg, const uint8_t *pData, uint16_t Size);


int My_I2C_SendBytes(I2C_HandleTypeDef *hi2c, uint8_t Addr, const uint8_t *pData, uint16_t Size);
int My_I2C_ReceiveBytes(I2C_HandleTypeDef *hi2c, uint8_t Addr, uint8_t *pBuffer, uint16_t Size);
int My_I2C_RegReadBytes(I2C_HandleTypeDef *hi2c, uint8_t Addr, uint8_t Reg, uint8_t *pBuffer, uint16_t Size);
int My_I2C_MemWriteBytes(I2C_HandleTypeDef *hi2c, uint8_t Addr, uint8_t Reg, const uint8_t *pData, uint16_t Size);

#endif
