#include "MotorEvent.h"
#include "AuroFOC.h"
#include "AuroPID.h"
#include "as5047p_bsp_drv.h"
#include "adc.h"
#include "protocol.h"

AuroFOC motorA;
AuroFOC motorB;


void MotorEvent_Start(void){
	motorA.motorID = 10;
	motorA.htim = &htim1;
	motorA.hadc = &hadc1;
	motorA.as5047p.hspi  = &hspi3;
	motorA.as5047p.CS_Pin = SPI3_CS_Pin;
	motorA.as5047p.CS_Port = SPI3_CS_GPIO_Port;
	AS5047P_bsp_init( &motorA.as5047p);
	motorA.Uq = 1.0;
	motorA.Ud = 0.0;
	motorA.Ts = 1;
	motorA.Udc = 12;
	motorA.K = SQRT_3*motorA.Ts/motorA.Udc;
	motorA.limit.max_uq = 6;
	motorA.limit.max_ud = 6;
	motorA.limit.max_iq = 4;
	motorA.limit.max_id = 4;
	motorA.limit.max_speed = 1000;
	motorA.limit.max_position = 5000;
	motorA.limit.min_uq = -6;
	motorA.limit.min_ud = -6;
	motorA.limit.min_iq = -4;
	motorA.limit.min_id = -4;
	motorA.limit.min_speed = -1000;
	motorA.limit.min_position = -5000;
	motorA.Pole_Pair = 7;
	motorA.motor_rotate_direct = 1;
	motorA.mechanical_offset = 301.464;
	motorA.focmode = stop_loop_mode;
	motorA.aim.aim_iq = 0;
	motorA.aim.aim_id = 0;
	motorA.aim.aim_speed = 0;
	motorA.aim.aim_position = 0;
	PID_Init( &motorA.iq_pid , 3.0f , 0.0146f , 0 , 200);
	PID_Init( &motorA.id_pid , 2.8f , 0.0014f , 0 , 200);
	PID_Init( &motorA.speed_pid , 0.1256f , 0.00068f , 0 , 400);
	PID_Init( &motorA.position_pid , 4.0f , 0.02f , 0 , 200);
	
	motorB.motorID = 20;
	motorB.htim = &htim8;
	motorB.hadc = &hadc2;
	motorB.as5047p.hspi  = &hspi2;
	motorB.as5047p.CS_Pin = SPI2_CS_Pin;
	motorB.as5047p.CS_Port = SPI2_CS_GPIO_Port;
	AS5047P_bsp_init( &motorB.as5047p);
	motorB.Uq = 1.0;
	motorB.Ud = 0.0;
	motorB.Uq = 1.0;
	motorB.Ud = 0.0;
	motorB.Ts = 1;
	motorB.Udc = 12;
	motorB.K = SQRT_3*motorB.Ts/motorB.Udc;
	motorB.limit.max_uq = 6;
	motorB.limit.max_ud = 6;
	motorB.limit.max_iq = 4;
	motorB.limit.max_id = 4;
	motorB.limit.max_speed = 1000;
	motorB.limit.max_position = 5000;
	motorB.limit.min_uq = -6;
	motorB.limit.min_ud = -6;
	motorB.limit.min_iq = -4;
	motorB.limit.min_id = -4;
	motorB.limit.min_speed = -1000;
	motorB.limit.min_position = -5000;
	motorB.Pole_Pair = 7;
	motorB.motor_rotate_direct = 1;
	motorB.mechanical_offset = 142.835;
	motorB.focmode = stop_loop_mode;
	motorB.aim.aim_iq = 0;
	motorB.aim.aim_id = 0;
	motorB.aim.aim_speed = 0;
	motorB.aim.aim_position = 0;
	PID_Init( &motorB.iq_pid , 3.0f , 0.0146f , 0 , 200);
	PID_Init( &motorB.id_pid , 2.8f , 0.0014f , 0 , 200);
	PID_Init( &motorB.speed_pid , 0.125f , 0.00066f , 0 , 400);
	PID_Init( &motorB.position_pid , 4.0f , 0.02f , 0 , 200);
	
	foc_start_adc( &motorA );
	foc_start_adc( &motorB );
	
	foc_start_pwm( &motorA );
	foc_start_pwm( &motorB );
}

/** adc注入中断**/
void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef* hadc){
	
    if( hadc == &hadc1){
		foc_update_adc( &motorA , hadc1.Instance->JDR1 , hadc1.Instance->JDR2 , 0 );
		foc_control( &motorA );
		foc_control( &motorB );
    }
    else if( hadc == &hadc2){
		foc_update_adc( &motorB , hadc2.Instance->JDR1 , hadc2.Instance->JDR2 , 0 );
    }
}
