
#ifndef __MPU6050_BSP_DRV_H_
#define __MPU6050_BSP_DRV_H_

#include "main.h"
#include "iic_bsp_drv.h"




//mpu6050�Ĵ���
#define MPU6050Addr     0xD0
#define ACCEL_XOUT_H    0x3B
#define ACCEL_XOUT_L    0x3C
#define ACCEL_YOUT_H    0x3D
#define ACCEL_YOUT_L    0x3E
#define ACCEL_ZOUT_H    0x3F
#define ACCEL_ZOUT_L    0x40

#define GYRO_XOUT_H     0x43
#define GYRO_XOUT_L     0x44
#define GYRO_YOUT_H     0x45
#define GYRO_YOUT_L     0x46
#define GYRO_ZOUT_H     0x47
#define GYRO_ZOUT_L     0x48

#define PWR_MGMT_1      0x6B
#define PWR_MGMT_2      0x6C
#define SMPLRT_DIV      0x19
#define MPU_CONFIG      0x1A
#define GYRO_CONFIG     0x1B
#define ACCEL_CONFIG    0x1C

#define MPU_FIFO_EN_REG 0x23

#define MPU_INT_EN		0x38
#define MPU_USER_CTRL_REG						0X6A	//用户控制寄存器
#define TEMP_H			0x65
#define TEMP_L			0x66

#define MPU6050ID       0x75


typedef struct MPU6050_DATA{
	float accx;
	float accy;
	float accz;
	
	float gyrox;
	float gyroy;
	float gyroz;
	float gyrox_offset;
	float gyroy_offset;
	float gyroz_offset;
		
	float last_accx;
	float last_accy;
	float last_accz;
	
	float last_gyrox;
	float last_gyroy;
	float last_gyroz;
	
	
}MPU6050_DATA;

typedef struct AuroAngle{
	float roll;
	float pitch;
	float yaw;
	float temp;
	
	float last_roll;
	float last_pitch;
	float last_yaw;
	
	
	float roll_offset;
	float pitch_offset;
}AuroAngle;



typedef struct AuroMPU6050{
	AuroIIC iic;
	AuroAngle angle;
	MPU6050_DATA data;
	float	dt;
}AuroMPU6050;


void MPU6050_bsp_init( AuroMPU6050 *mpu6050 );
int MPU6050_bsp_dmp_init( AuroMPU6050 *mpu6050);

uint8_t MPU6050_bsp_read_id( AuroMPU6050 *mpu6050 );

void MPU6050_bsp_read_angle( AuroMPU6050 *mpu6050 );

void MPU6050_bsp_read_angle_dmp(AuroMPU6050 *mpu6050 );

void _MPU6050_bsp_read_raw_data( AuroMPU6050 *mpu6050 );
void _MPU6050_bsp_data_filter( AuroMPU6050 *mpu6050 );
void _MPU6050_bsp_posture( AuroMPU6050 *mpu6050 );

#endif
