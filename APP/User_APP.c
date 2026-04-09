 
#include "User_App.h"
#include "MotorEvent.h"
#include "LcdEvent.h"
#include "protocol.h"
#include "AuroFOCCOMM.h"
#include "AuroCar.h"
#include "AuroCarCOMM.h"

#include "encoderkey_bsp_drv.h"
#include "Page_Manage.h"
void App_Main(){	
	HAL_GPIO_WritePin( LED0_GPIO_Port , LED0_Pin , 0);
	HAL_GPIO_WritePin( LED1_GPIO_Port , LED1_Pin , 1);
	
	MotorEvent_Start();   //启动电机    
	LcdEvent_Start();	  //启动屏幕                                                                                                                                                  
	
	package_init();		   //初始化数据协议包	
	AuroCar_init( );       //初始化小车

	HAL_TIM_Base_Start_IT(&htim6);  //启动定时器6
	HAL_TIM_Base_Start_IT(&htim7);  //启动定时器7
	                                                                            
	while(1){          
		//处理按键
		EncoderKeyState state =  get_key_state();
		dealEncoderkeyEvent( state );
		
		//处理nrf24l01无线模块输入
		if( nrf24l01_recv_flag == 1 ){
			nrf24l01_recv_flag = 0;
			if( nrf24l01_recv_packet( &nrf24l01 , protocol_ctrl.nrf24l01.rx_buff ) == 0 ){
				protocol_ctrl.nrf24l01.len += NRF_RX_PLOAD_WIDTH;
				package_analysis( &protocol_ctrl.nrf24l01 );	
			}
		}
		
		//处理nrf24l01无线模块发送
		if( WirelessSendType == 1 ){
			AuroCarSendSpeed();
			WirelessSendType = 0;
		}
		else if( WirelessSendType == 2 ){
			AuroCarSendTurn();
			WirelessSendType = 0;
		}
		if( nrf24l01.mode_change_flag == 1 ){
			nrf24l01_bsp_set_tx_mode(&nrf24l01);
			nrf24l01.mode = NRF24L01_MODE_SEND; 
			nrf24l01.mode_change_flag = 0;
		}
		else if( nrf24l01.mode_change_flag == 2 ){
			nrf24l01_bsp_set_rx_mode(&nrf24l01);
			nrf24l01.mode = NRF24L01_MODE_RECV; 
			nrf24l01.mode_change_flag = 0;
		} 
	}                  
}	
static int led_cnt = 0;
static int led_status = 0;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if( htim->Instance == TIM6 )  //定时器中断 1ms
	{
		motor_poll_send();
	}
	else if( htim->Instance == TIM7 ){ //定时器中断 10ms
		AuroCarCtrl( &car );
		car_poll_send();
		led_cnt += 1;
		if( led_cnt == 80 ){
			HAL_GPIO_WritePin( LED0_GPIO_Port , LED0_Pin , led_status);
			HAL_GPIO_WritePin( LED1_GPIO_Port , LED1_Pin , ~led_status);
			led_status = ~led_status;
			led_cnt = 0;
		}
	}
}