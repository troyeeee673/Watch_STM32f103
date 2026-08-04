#include "MyI2C.h"
#include "drv_i2c_soft.h"

void MyI2C_Init(void)
{
	DrvI2cSoft_Init();
}

void MyI2C_Start(void)
{
	DrvI2cSoft_Start();
}

void MyI2C_Stop(void)
{
	DrvI2cSoft_Stop();
}

void MyI2C_SendByte(uint8_t Byte)
{
	DrvI2cSoft_SendByte(Byte);
}

uint8_t MyI2C_ReceiveByte(void)
{
	return DrvI2cSoft_ReceiveByte();
}

void MyI2C_SendAck(uint8_t AckBit)
{
	DrvI2cSoft_SendAck(AckBit);
}

uint8_t MyI2C_ReceiveAck(void)
{
	return DrvI2cSoft_ReceiveAck();
}
