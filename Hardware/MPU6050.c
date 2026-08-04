#include "MPU6050.h"
#include "drv_mpu6050.h"

void MPU6050_WriteReg(uint8_t RegAddress, uint8_t Data)
{
	DrvMpu6050_WriteReg(RegAddress, Data);
}

uint8_t MPU6050_ReadReg(uint8_t RegAddress)
{
	return DrvMpu6050_ReadReg(RegAddress);
}

void MPU6050_Init(void)
{
	DrvMpu6050_Init();
}

uint8_t MPU6050_GetID(void)
{
	return DrvMpu6050_GetId();
}

void MPU6050_GetData(int16_t *AccX, int16_t *AccY, int16_t *AccZ,
						int16_t *GyroX, int16_t *GyroY, int16_t *GyroZ)
{
	DrvMpu6050RawData data;

	DrvMpu6050_ReadRaw(&data);
	*AccX = data.accX;
	*AccY = data.accY;
	*AccZ = data.accZ;
	*GyroX = data.gyroX;
	*GyroY = data.gyroY;
	*GyroZ = data.gyroZ;
}
