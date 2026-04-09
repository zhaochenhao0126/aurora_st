
#ifndef __AUROCAR_H_
#define __AUROCAR_H_

#include "main.h"
#include "AuroPID.h"
#include "mpu6050_bsp_drv.h"


typedef enum AuroCarMode{
	car_stop = 0,			//暂停模式
	car_normal,				//平衡车模式
	car_control,			//无线控制模式
}AuroCarMode;

typedef struct AuroCar{
	uint16_t car_id;
	AuroCarMode	car_mode;
	float       car_speed;
	float       car_diversion_angle;
	AuroMPU6050 mpu6050  ;
	AuroPID balance_pid  ;
	AuroPID speed_pid    ;
	AuroPID diversion_pid;
}AuroCar;


void AuroCar_init( );
void AuroCar_enter( );
void AuroCar_exit();
void AuroCar_WireLessControl();

void AuroCarUpdateSpeed( float speed_left , float speed_right );
void AuroCarCtrl( AuroCar *car );
void AuroCarWireless( AuroCar *car );

void AuroCarSendSpeed();
void AuroCarSendTurn();

extern AuroCar car;
extern uint8_t WirelessSendType;
#endif
