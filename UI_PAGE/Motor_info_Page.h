#ifndef __MOTOR_INFO_PAGE_H_
#define __MOTOR_INFO_PAGE_H_


#include "AuroFont.h"
#include "AuroLabel.h"
#include "encoderkey_bsp_drv.h"




typedef struct Motor_Info_Page_Info{
	int cnt;
	float left_label_value[5];
	AuroLabel_Info left_id_label;
	AuroLabel_Info left_label[5];
	float right_label_value[5];
	AuroLabel_Info right_id_label;
	AuroLabel_Info right_label[5];

}Motor_Info_Page_Info;


void motor_info_page_load();
void motor_info_page_reloadid();
void motor_info_page_reload();
void motor_info_page_update();



uint8_t deal_motor_info_page_event( EncoderKeyState key_state );






#endif