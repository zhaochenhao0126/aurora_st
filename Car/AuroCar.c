
#include "AuroCar.h"
#include "MotorEvent.h"
#include "AuroPID.h"
#include "LcdEvent.h"

#include "protocol.h"
AuroCar car;
uint8_t WirelessSendType = 0;
void AuroCar_init(){
	car.car_id = 0x01;
	car.car_mode = car_stop;
	car.car_speed = 0;
	
	car.mpu6050.iic.SCL_Pin = MPU6050_SCL_Pin;
	car.mpu6050.iic.SCL_Port = MPU6050_SCL_GPIO_Port;
	car.mpu6050.iic.SDA_Pin = MPU6050_SDA_Pin;
	car.mpu6050.iic.SDA_Port = MPU6050_SDA_GPIO_Port;
	car.mpu6050.dt = 0.01;	
	MPU6050_bsp_init( &car.mpu6050 );


	PID_Init( &car.balance_pid , 4.0f , 0.000f , 0.08f , 400);
	PID_Init( &car.speed_pid   , 2.46f , 0.01125f , 0.0f , 300);
	//car.car_left_speed = 0;
	//car.car_right_speed = 0;
	
	AuroCarUpdateSpeed( 0 , 0);  //设置电机速度
//	AuroCar_enter( &car );       //设置电机运行模式
	
//	AuroCar_WireLessControl();
}

//使电机进入速度控制模式
void AuroCar_enter( ){
	//设置电机运行模式
	car.car_mode = car_normal;
	motorA.focmode = speed_loop_mode;
	motorB.focmode = speed_loop_mode;
	nrf24l01.mode_change_flag = 2;
}
//使电机退出速度控制模式
void AuroCar_exit(){
	car.car_mode = car_stop;
	motorA.focmode = stop_loop_mode;
	motorB.focmode = stop_loop_mode;
	nrf24l01.mode_change_flag = 2;
}
//进入无线控制模式
void AuroCar_WireLessControl(){
	car.car_mode = car_control;
	motorA.focmode = stop_loop_mode;
	motorB.focmode = stop_loop_mode;
	nrf24l01.mode_change_flag = 1;
}

//小车控制中心
void AuroCarCtrl( AuroCar *car ){
	if( car->car_mode == car_stop )
		return;
	else if( car->car_mode == car_control ){
		AuroCarWireless( car );	
		return;
	}
	float speed_left;
	float speed_right;
	float balance_fb;
	float speed_fb;
	float lr_speed_sum;
	static float lr_speed_sum_last = 0;
	
	MPU6050_bsp_read_angle( &car->mpu6050 ); //获取小车角度
	if( car->mpu6050.angle.pitch > 50 || car->mpu6050.angle.pitch < -50 ){
		AuroCar_exit();
	}
	//平衡PID控制
	balance_fb = Vec_PID_cal(&car->balance_pid , car->mpu6050.angle.pitch , car->mpu6050.data.gyroy );
	
	//速度PID控制
	lr_speed_sum = car->car_speed  + (motorA.as5047p.speed - motorB.as5047p.speed);
	lr_speed_sum = lr_speed_sum_last * 0.2 + lr_speed_sum * 0.8;
	lr_speed_sum_last = lr_speed_sum;
	speed_fb   = PID_cal(&car->speed_pid , 0 , lr_speed_sum );
	
	//速度汇总输出
	speed_left  =  balance_fb + speed_fb;
	speed_right =  balance_fb + speed_fb;
	
	
	
	AuroCarUpdateSpeed( speed_left , speed_right );
}

void AuroCarWireless( AuroCar *car ){
	static int time = 0;
	time += 1;
	if( time == 5 ) 
		time = 0;
	else
		return;
	MPU6050_bsp_read_angle( &car->mpu6050 );
	WirelessSendType = 1;
	while( WirelessSendType == 0);
	WirelessSendType = 2;
}

void AuroCarSendSpeed(){
	COMM_MSG_PACKAGE package;
	float speed;
	speed = car.mpu6050.angle.pitch * 2.0f;
	
	package.head = 0xED;
	package.tail = 0xED;
	package.func1= 0x2A;
	package.func3= 0x01;
	package.motor_id = car.car_id;
	package.id = 0x01;
	
	package.func2 = 0x21;
	package.data1.f = speed;
	
	package_send( package , nrf24l01_type );
}
void AuroCarSendTurn(){
	COMM_MSG_PACKAGE package;
	float turn;
	
	turn = car.mpu6050.angle.roll * 2.0f;
	
	package.head = 0xED;
	package.tail = 0xED;
	package.func1= 0x2A;
	package.func3= 0x01;
	package.motor_id = car.car_id;
	package.id = 0x01;
	
	package.func2 = 0x22;
	package.data1.f = turn;
	
	package_send( package , nrf24l01_type );

}




//更新电机速度
void AuroCarUpdateSpeed( float speed_left , float speed_right ){
	if( speed_left > 2500 )
		speed_left = 2500;
	else if( speed_left < -2500)
		speed_left = -2500;
	else
		speed_left = speed_left;
	
	if( speed_right > 2500 )
		speed_right = 2500;
	else if( speed_right < -2500)
		speed_right = -2500;
	else
		speed_right = speed_right;
	
	motorA.aim.aim_speed 	  = speed_left / motorA.as5047p.speed_rpm_param;;
	motorA.aim.aim_speeed_rpm = speed_left;
	motorB.aim.aim_speed      = -(speed_right / motorB.as5047p.speed_rpm_param);
	motorB.aim.aim_speeed_rpm = -speed_right;
}