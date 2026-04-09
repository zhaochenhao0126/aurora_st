#include "stdio.h"
#include "Motor_info_Page.h"
#include "Menu_Page.h"
#include "LcdEvent.h"
#include "MotorEvent.h"
Motor_Info_Page_Info motor_info;




void motor_info_page_load(){
	
	motor_info.cnt = 0;

	motor_info.left_id_label.color = 0x00EF;
	motor_info.left_id_label.sel_color = BG_COLOR;
	motor_info.left_id_label.font.font_size = font_size_big;
	motor_info.left_id_label.x = 42;
	motor_info.left_id_label.y = 10;
	snprintf( motor_info.left_id_label.str , 50 , "ID 20");
	
	
	motor_info.left_label[0].color = 0x0000;
	motor_info.left_label[0].sel_color = BG_COLOR;
	motor_info.left_label[0].font.font_size = font_size_small ;
	motor_info.left_label[0].x = 10;
	motor_info.left_label[0].y = 60;
	motor_info.left_label_value[0] = 0;
    snprintf( motor_info.left_label[0].str , 50 , "电流 %.3lf A",motor_info.left_label_value[0]);
	
	motor_info.left_label[1].color = 0x0000;
	motor_info.left_label[1].sel_color = BG_COLOR;
	motor_info.left_label[1].font.font_size = font_size_small ;
	motor_info.left_label[1].x = 10;
	motor_info.left_label[1].y = 100;
	motor_info.left_label_value[1] = 0;
	snprintf( motor_info.left_label[1].str , 50 , "速度 %.2lf R",motor_info.left_label_value[1]);

	motor_info.left_label[2].color = 0x0000;
	motor_info.left_label[2].sel_color = BG_COLOR;
	motor_info.left_label[2].font.font_size = font_size_small ;
	motor_info.left_label[2].x = 10;
	motor_info.left_label[2].y = 140;
	motor_info.left_label_value[2] = 0;
	snprintf( motor_info.left_label[2].str , 50 , "位置 %.2lf 度",motor_info.left_label_value[2]);

	
	
	
	motor_info.right_id_label.color = 0x00EF;
	motor_info.right_id_label.sel_color = BG_COLOR;
	motor_info.right_id_label.font.font_size = font_size_big ;
	motor_info.right_id_label.x = 212;
	motor_info.right_id_label.y = 10;
	snprintf( motor_info.right_id_label.str , 50 , "ID 10");
	
	motor_info.right_label[0].color = 0x0000;
	motor_info.right_label[0].sel_color = BG_COLOR;
	motor_info.right_label[0].font.font_size = font_size_small ;
	motor_info.right_label[0].x = 170;
	motor_info.right_label[0].y = 60;
	motor_info.right_label_value[0] = 0;
    snprintf( motor_info.right_label[0].str , 50 , "电流 %.3lf A",motor_info.right_label_value[0]);
	
	motor_info.right_label[1].color = 0x0000;
	motor_info.right_label[1].sel_color = BG_COLOR;
	motor_info.right_label[1].font.font_size = font_size_small ;
	motor_info.right_label[1].x = 170;
	motor_info.right_label[1].y = 100;
	motor_info.right_label_value[1] = 0;
	snprintf( motor_info.right_label[1].str , 50 , "速度 %.2lf R",motor_info.right_label_value[1]);

	motor_info.right_label[2].color = 0x0000;
	motor_info.right_label[2].sel_color = BG_COLOR;
	motor_info.right_label[2].font.font_size = font_size_small ;
	motor_info.right_label[2].x = 170;
	motor_info.right_label[2].y = 140;
	motor_info.right_label_value[2] = 0;
	snprintf( motor_info.right_label[2].str , 50 , "位置 %.2lf 度",motor_info.right_label_value[2]);
	
	
}
void motor_info_page_reloadid(){
	AuroLabel_draw_str(  motor_info.left_id_label ); 
	AuroLabel_draw_str(  motor_info.right_id_label ); 
}

void motor_info_page_reload(){
//	snprintf( motor_info.left_label[0].str , 50 , "电流             ");
//	snprintf( motor_info.left_label[1].str , 50 , "速度             ");
//	snprintf( motor_info.left_label[2].str , 50 , "位置             ");
//	snprintf( motor_info.right_label[0].str , 50 , "电流            ");
//	snprintf( motor_info.right_label[1].str , 50 , "速度            ");
//	snprintf( motor_info.right_label[2].str , 50 , "位置            ");
//	
//	
//	AuroLabel_draw_str(  motor_info.left_label[0] ); 
//	AuroLabel_draw_str(  motor_info.left_label[1] ); 
//	AuroLabel_draw_str(  motor_info.left_label[2] ); 

//	AuroLabel_draw_str(  motor_info.right_label[0] ); 
//	AuroLabel_draw_str(  motor_info.right_label[1] ); 
//	AuroLabel_draw_str(  motor_info.right_label[2] ); 
	
	
	snprintf( motor_info.left_label[0].str , 50 , "电流 %.3lf A",motor_info.left_label_value[0]);
	snprintf( motor_info.left_label[1].str , 50 , "速度 %.2lf R",motor_info.left_label_value[1]);
	snprintf( motor_info.left_label[2].str , 50 , "位置 %.2lf 度",motor_info.left_label_value[2]);
	snprintf( motor_info.right_label[0].str , 50 , "电流 %.3lf A",motor_info.right_label_value[0]);
	snprintf( motor_info.right_label[1].str , 50 , "速度 %.2lf R",motor_info.right_label_value[1]);
	snprintf( motor_info.right_label[2].str , 50 , "位置 %.2lf 度",motor_info.right_label_value[2]);
	
	
	AuroLabel_draw_str(  motor_info.left_label[0] ); 
	AuroLabel_draw_str(  motor_info.left_label[1] ); 
	AuroLabel_draw_str(  motor_info.left_label[2] ); 

	AuroLabel_draw_str(  motor_info.right_label[0] ); 
	AuroLabel_draw_str(  motor_info.right_label[1] ); 
	AuroLabel_draw_str(  motor_info.right_label[2] ); 
}


void motor_info_page_update(){
	motor_info.cnt += 1;
	motor_info.left_label_value[0] += motorB.Iq;
	motor_info.left_label_value[1] += motorB.as5047p.speed_rpm;
	motor_info.left_label_value[2] += motorB.as5047p.postion;
	
	
	motor_info.right_label_value[0] += motorA.Iq;
	motor_info.right_label_value[1] += motorA.as5047p.speed_rpm;
	motor_info.right_label_value[2] += motorA.as5047p.postion;
	
	if( motor_info.cnt == 20 ){
		motor_info.left_label_value[0] /= 10.0f;
		motor_info.left_label_value[1] /= 10.0f;
		motor_info.left_label_value[2] /= 10.0f;
		
		motor_info.right_label_value[0] /= 10.0f;
		motor_info.right_label_value[1] /= 10.0f;
		motor_info.right_label_value[2] /= 10.0f;
	
		motor_info_page_reload();
		motor_info.cnt = 0;
		motor_info.left_label_value[0] = 0.0f;
		motor_info.left_label_value[1] = 0.0f;
		motor_info.left_label_value[2] = 0.0f;
		motor_info.right_label_value[0] = 0.0f;
		motor_info.right_label_value[1] = 0.0f;
		motor_info.right_label_value[2] = 0.0f;
	}
}


uint8_t deal_motor_info_page_event( EncoderKeyState key_state ){
	uint8_t status = motor_info_label_index + 1;
	motor_info_page_update();
	
	switch (key_state){
		case EncoderKey_Click:
			LCD_bsp_draw_full( &lcd , BG_COLOR );
			status  = 0;
			break;
		default:
			break;
	}
	return status;
}