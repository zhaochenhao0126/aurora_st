
#include "AuroFOC.h"
#include "math.h"
#include "arm_math.h"


void foc_init( AuroFOC *foc ){
	
}


void foc_start_adc( AuroFOC *foc ){
	__HAL_ADC_ENABLE_IT( foc->hadc , ADC_IT_JEOC );
    HAL_ADCEx_InjectedStart( foc->hadc );
    HAL_TIM_PWM_Start( foc->htim , TIM_CHANNEL_4); //������ʱ��1
}
void foc_update_adc( AuroFOC *foc , uint32_t uu , uint32_t uv , uint32_t uw){
    float Uu_ = ((float)((int)uu - (int)2048)) *  0.001611328f;
    float Uv_ = ((float)((int)uv - (int)2048)) *  0.001611328f;
	foc->Ia = foc->Ia * 0.2f + 2.2857142856f * Uu_;//0.8f * (Uu_ * 2.857142857f);// (ADC_multiple * Sample_R);
	foc->Ib = foc->Ib * 0.2f + 2.2857142856f * Uv_;//0.8f * (Uv_ * 2.857142857f);// (ADC_multiple * Sample_R);
	foc->Ic = foc->Ic * 0.2f + 0.8f * (-(foc->Ia + foc->Ib));
}

void foc_halt_pwm( AuroFOC *foc ){
	__HAL_TIM_SetCompare( foc->htim , TIM_CHANNEL_1 , 0 );//ARR_10Khz
    __HAL_TIM_SetCompare( foc->htim , TIM_CHANNEL_2 , 0 );//ARR_10Khz
    __HAL_TIM_SetCompare( foc->htim , TIM_CHANNEL_3 , 0 );//ARR_10Khz
}
void foc_start_pwm( AuroFOC *foc ){
	HAL_TIM_PWM_Start( foc->htim , TIM_CHANNEL_1 );
    HAL_TIM_PWM_Start( foc->htim , TIM_CHANNEL_2 );
    HAL_TIM_PWM_Start( foc->htim , TIM_CHANNEL_3 );

    HAL_TIMEx_PWMN_Start( foc->htim , TIM_CHANNEL_1 );
    HAL_TIMEx_PWMN_Start( foc->htim , TIM_CHANNEL_2 );
    HAL_TIMEx_PWMN_Start( foc->htim , TIM_CHANNEL_3 );


    __HAL_TIM_SET_COMPARE( foc->htim , TIM_CHANNEL_1 , 0 );
    __HAL_TIM_SET_COMPARE( foc->htim , TIM_CHANNEL_2 , 0 );
    __HAL_TIM_SET_COMPARE( foc->htim , TIM_CHANNEL_3 , 0 );

    __HAL_TIM_ENABLE_IT( foc->htim  ,TIM_IT_UPDATE ); //开启注入中断
}

//电机控制
void foc_control( AuroFOC *foc ){
	switch( foc->focmode ){
		case stop_loop_mode: _foc_stop_loop( foc ); break;
		case selftest_loop_mode: _foc_selftest_loop( foc ) ; break;
		case open_loop_mode: _foc_open_loop( foc ); break;
		case i_loop_mode: _foc_i_loop( foc ); break;
		case speed_loop_mode: _foc_speed_loop( foc ); break;
		case position_loop_mode: _foc_position_loop( foc ); break;
		case calibration_angle_pole_pair_mode: _foc_calibration_angle_pole_pair_mode( foc ); break;
		default: _foc_stop_loop( foc ); break;
	}
}
//暂停
void _foc_stop_loop( AuroFOC *foc ){
	//_foc_get_angle( foc );
	foc_halt_pwm( foc );
}

//自测
void _foc_selftest_loop( AuroFOC *foc ){
	foc->as5047p.angle += 0.04f;  //角度自增
	_foc_cal_sincos( foc );
    _foc_clark( foc );
    _foc_park( foc );
    _foc_ipark( foc ); 
    _foc_svpwm( foc );
}

//开环
void _foc_open_loop( AuroFOC *foc ){
	_foc_get_angle( foc );
	_foc_cal_sincos( foc );
    _foc_clark( foc );
    _foc_park( foc );
    _foc_ipark( foc ); 
    _foc_svpwm( foc );
}
//电流环
void _foc_i_loop( AuroFOC *foc ){
	_foc_get_angle( foc );
	_foc_cal_sincos( foc );
	_foc_clark( foc );
    _foc_park( foc );
	
	
	foc->Uq = PI_cal( &foc->iq_pid , foc->Iq , foc->aim.aim_iq );
	foc->Ud = PI_cal( &foc->id_pid , foc->Id , foc->aim.aim_id );
	
	//UqUd限制
	foc->Uq = _foc_value_limit( foc->Uq , foc->limit.max_uq , foc->limit.min_uq );
	foc->Ud = _foc_value_limit( foc->Ud , foc->limit.max_ud , foc->limit.min_ud );
	
	_foc_ipark( foc );
	_foc_svpwm( foc );
}
//速度环
void _foc_speed_loop( AuroFOC *foc ){
	_foc_get_angle( foc );
	_foc_cal_sincos( foc );
	_foc_clark( foc );
    _foc_park( foc );
		
	if( foc->as5047p.angle_refresh_cnt == 0 ){
		if( foc->motor_rotate_direct == ENABLE ){
			foc->speed_pid.P = fabsf(foc->speed_pid.P);
			foc->speed_pid.I = fabsf(foc->speed_pid.I);
		}
		else{
			foc->speed_pid.P = -fabsf(foc->speed_pid.P);
			foc->speed_pid.I = -fabsf(foc->speed_pid.I);
		}
		
		foc->aim.aim_iq = PI_cal( &foc->speed_pid , foc->as5047p.speed , foc->aim.aim_speed );
		foc->aim.aim_iq = _foc_value_limit( foc->aim.aim_iq , foc->limit.max_iq , foc->limit.min_iq );
	}
	
	foc->Uq = PI_cal( &foc->iq_pid , foc->Iq , foc->aim.aim_iq );
	foc->Ud = PI_cal( &foc->id_pid , foc->Id , foc->aim.aim_id );
	
	foc->Uq = _foc_value_limit( foc->Uq , foc->limit.max_uq , foc->limit.min_uq );
	foc->Ud = _foc_value_limit( foc->Ud , foc->limit.max_ud , foc->limit.min_ud );
	
	_foc_ipark( foc );
	_foc_svpwm( foc );
}
//位置环
void _foc_position_loop( AuroFOC *foc ){
	_foc_get_angle( foc );
	_foc_cal_sincos( foc );
	_foc_clark( foc );
    _foc_park( foc );
		
	if( foc->as5047p.angle_refresh_cnt == 0 ){
		foc->aim.aim_speed = 0.01f * PI_cal( &foc->position_pid , foc->as5047p.postion , foc->aim.aim_position );
		
		foc->aim.aim_speed = _foc_value_limit( foc->aim.aim_speed , foc->limit.max_speed , foc->limit.min_speed );
		
		if( foc->motor_rotate_direct == ENABLE ){
			foc->speed_pid.P = fabsf(foc->speed_pid.P);
			foc->speed_pid.I = fabsf(foc->speed_pid.I);
		}
		else{
			foc->speed_pid.P = -fabsf(foc->speed_pid.P);
			foc->speed_pid.I = -fabsf(foc->speed_pid.I);
		}
		
		foc->aim.aim_iq = PI_cal( &foc->speed_pid , foc->as5047p.speed , foc->aim.aim_speed );
		foc->aim.aim_iq = _foc_value_limit( foc->aim.aim_iq , foc->limit.max_iq , foc->limit.min_iq );
	}
	
	foc->Uq = PI_cal( &foc->iq_pid , foc->Iq , foc->aim.aim_iq );
	foc->Ud = PI_cal( &foc->id_pid , foc->Id , foc->aim.aim_id );
	
	foc->Uq = _foc_value_limit( foc->Uq , foc->limit.max_uq , foc->limit.min_uq );
	foc->Ud = _foc_value_limit( foc->Ud , foc->limit.max_ud , foc->limit.min_ud );
	
	_foc_ipark( foc );
	_foc_svpwm( foc );
}
//电机校准
void _foc_calibration_angle_pole_pair_mode( AuroFOC *foc ){
	float angle_start , angle_end;
	float angle_temp;
    float sum = 0.0f;
	int i;
	int direction_sum = 0;
	__disable_irq();   //取消中断
	foc->Uq = 0.0f;
	foc->Ud = 0.8f;
	foc->Pole_Pair = 1;
	foc->as5047p.angle = 0;
	_foc_cal_sincos( foc );
	_foc_ipark( foc );
	_foc_svpwm( foc );
	_foc_delay(200);
	angle_start = AS5047P_bsp_read_angle( &foc->as5047p , 1);
	angle_temp = angle_start;
	foc->as5047p.angle = 0;
	for( i = 0 ;i < 3600 * 3; i+= 2 ) {
		foc->as5047p.angle = i * 0.1f;
		_foc_cal_sincos( foc );
		_foc_ipark( foc );
		_foc_svpwm( foc );
		_foc_delay(200);
		angle_end = AS5047P_bsp_read_angle( &foc->as5047p , 1);
		if( i % 450 == 0 ){
			float angle_offset = fabsf( angle_end  - angle_start );
			if( angle_offset > 200 )
				angle_offset = 360 - angle_offset;
			sum += nearbyint((i * 0.1f) /  (float)angle_offset);
		}
		if( angle_end - angle_temp > 0 )
			direction_sum += 1;
		else
			direction_sum -= 1;
		angle_temp = angle_end;
	}
	angle_start = AS5047P_bsp_read_angle( &foc->as5047p , 1);
	for(i = (3600 * 3) - 2; i >= 0 ; i -= 2) {
		foc->as5047p.angle = i * 0.1f;
		_foc_cal_sincos( foc );
		_foc_ipark( foc );
		_foc_svpwm( foc );
		_foc_delay(200);
		angle_end = AS5047P_bsp_read_angle( &foc->as5047p , 1);
		if( i % 450 == 0 || i == 0 ){
			float angle_offset = fabsf( angle_end - angle_start );
			if( angle_offset > 180 )
				angle_offset = 360 - angle_offset;
			sum += nearbyint(((3600*3.0f - i) * 0.1f) /  (float)angle_offset);
			
		}
		if( angle_end - angle_temp < 0 )
			direction_sum += 1;
		else
			direction_sum -= 1;
		angle_temp = angle_end;
	}
	foc->Pole_Pair = 7;//(int)(sum / ( 8*2*3 ));
	sum = 0.0f;
	for( i = 0 ; i < 40 ; i++ ){
		AS5047P_bsp_read_angle( &foc->as5047p,1);
		sum += foc->as5047p.angle;
	}
	foc->mechanical_offset = sum / 40.0f;
	if( direction_sum > 0 )
		foc->motor_rotate_direct = ENABLE;
	else
		foc->motor_rotate_direct = DISABLE;
	
	foc->Uq = 0.7;
	foc->Ud = 0;
	foc->focmode = stop_loop_mode;
	
	__enable_irq();   //使能中断
}
void _foc_get_angle( AuroFOC *foc ){
	float angle;
	angle = AS5047P_bsp_read_angle( &foc->as5047p,1);

	if( angle < foc->mechanical_offset )
		angle = foc->mechanical_offset - angle;
	else
		angle = foc->mechanical_offset + ( 360.0f - angle );
	if( foc->motor_rotate_direct == ENABLE )
		foc->as5047p.angle = 360 - angle;
	else 
		foc->as5047p.angle = angle;
}
void _foc_cal_sincos( AuroFOC *foc ){
	float e_angle; //电角度
	e_angle = foc->as5047p.angle * foc->Pole_Pair;
	while( e_angle > 360.f )
		e_angle -= 360.f;
	e_angle *= 0.0174532922222f;
	
	foc->sinVal = arm_sin_f32( e_angle );
	foc->cosVal = arm_cos_f32( e_angle );
	
//	foc->sinVal = sin( e_angle );
//	foc->cosVal = cos( e_angle );
	
}
void _foc_clark( AuroFOC *foc ){
	//foc->Ialpha = foc->Ia;
	//foc->Ibeta  = 0.5773502691896f * ( foc->Ia +  2*foc->Ib );
	arm_clarke_f32( foc->Ia , foc->Ib , &foc->Ialpha , &foc->Ibeta);
}
void _foc_park( AuroFOC *foc ){
//	foc->Iq =  ( -foc->Ialpha * foc->sinVal + foc->Ibeta * foc->cosVal );   
//	foc->Id =  ( foc->Ialpha * foc->cosVal + foc->Ibeta * foc->sinVal );  
	arm_park_f32( foc->Ialpha , foc->Ibeta , &foc->Id , &foc->Iq , foc->sinVal , foc->cosVal);
}
void _foc_ipark( AuroFOC *foc ){
   // foc->Ualpha = foc->Ud * foc->cosVal - foc->Uq * foc->sinVal;
  //  foc->Ubeta  = foc->Uq * foc->cosVal + foc->Ud * foc->sinVal;
	arm_inv_park_f32( foc->Ud , foc->Uq , &foc->Ualpha , &foc->Ubeta , foc->sinVal , foc->cosVal);
}



void _foc_svpwm( AuroFOC *foc ){
 // float K = SQRT_3*Ts/Udc;
    float U1,U2,U3;
    float T0=0,T1,T2,T3,T4,T5,T6,T7;
    float Ta,Tb,Tc;
    float sqrt_u,Ubeta_div2;
    uint8_t A,B,C,N,sector;
    sqrt_u = SQRT_3DIV2 * foc->Ualpha;
    Ubeta_div2 =  foc->Ubeta/2;
    U1 = foc->Ubeta;
//    U2 = -SQRT_3DIV2 * Ualpha - Ubeta/2;
//    U3 = SQRT_3DIV2 * Ualpha - Ubeta/2;
    U2 = -sqrt_u - Ubeta_div2;
    U3 = sqrt_u - Ubeta_div2;
    A = (U1 > 0) ? 1 : 0;
    B = (U2 > 0) ? 1 : 0;
    C = (U3 > 0) ? 1 : 0;
    N = (A<<2) + (B<<1) + (C);

    //扇区选择
    sector = ( N == 5) ? 1:
             ( N == 4) ? 2:
             ( N == 6) ? 3:
             ( N == 2) ? 4:
             ( N == 3) ? 5: 6;
	//根据扇区选择矢量作用时间
    switch (sector) {
        case 1:
            T4 = foc->K * U3;
            T6 = foc->K * U1;
           //归一化
            if( foc->Ts < T4 + T6){
                float k = foc->Ts / (T4 + T6);
                T4 = k * T4;
                T6 = k * T6;
            }
            T7 = (foc->Ts - T4 -T6) / 2;
            Ta = T4 + T6 + T0 + T7;
            Tb = T6 + T0 + T7;
            Tc = T0 + T7;
            break;
        case 2:
            T2 = -foc->K * U3;
            T6 = -foc->K * U2;
            //归一化
            if( foc->Ts < T2 + T6){
                float k = foc->Ts / (T2 + T6);
                T2 = k * T2;
                T6 = k * T6;
            }
            T7 = (foc->Ts - T2 -T6) / 2;
            Ta = T6 + T0 + T7;
            Tb = T2 + T6 + T0 + T7;
            Tc = T0 + T7;
            break;
        case 3:
            T2 = foc->K*U1;
            T3 = foc->K*U2;
            //归一化
            if( foc->Ts < T2 + T3){
                float k = foc->Ts / (T2 + T3);
                T2 = k * T2;
                T3 = k * T3;
            }
            T7 = (foc->Ts - T2 -T3) / 2;

            Ta = T0 + T7;
            Tb = T2 + T3 + T0 + T7;
            Tc = T3 + T0 + T7;
            break;
        case 4:
            T1 = -foc->K*U1;
            T3 = -foc->K*U3;
            //归一化
            if( foc->Ts < T1 + T3){
                float k = foc->Ts / (T1 + T3);
                T1 = k * T1;
                T3 = k * T3;
            }

            T7 = (foc->Ts - T1 -T3) / 2;
            Ta = T0 + T7;
            Tb = T3 + T0 + T7;
            Tc = T1 + T3 + T0 + T7;
            break;
        case 5:
            T1 = foc->K*U2;
            T5 = foc->K*U3;
            //归一化
            if( foc->Ts < T1 + T5){
                float k = foc->Ts / (T1 + T5);
                T1 = k * T1;
                T5 = k * T5;
            }
            T7 = (foc->Ts - T1 -T5) / 2;

            Ta = T5 + T0 + T7;
            Tb = T0 + T7;
            Tc = T1 + T5 + T0 + T7;
            break;
        case 6:
            T4 = -foc->K*U2;
            T5 = -foc->K*U1;
            //归一化
            if( foc->Ts < T4 + T5){
                float k = foc->Ts / (T4 + T5);
                T4 = k * T4;
                T5 = k * T5;
            }
            T7 = (foc->Ts - T4 -T5) / 2;
            Ta = T4 + T5 + T0 + T7;
            Tb = T0 + T7;
            Tc = T5 + T0 + T7;
            break;
    };
    _foc_update_pwm( foc , Ta , Tb , Tc );
}
void _foc_update_pwm( AuroFOC *foc , float tu , float tv , float tw ){
	tu = (tu > 0.8f) ? 0.8f : (tu < 0.0f) ? 0.0f : tu;
    tv = (tv > 0.8f) ? 0.8f : (tv < 0.0f) ? 0.0f : tv;
    tw = (tw > 0.8f) ? 0.8f : (tw < 0.0f) ? 0.0f : tw;
	foc->htim->Instance->CCR1 = (uint16_t)(tu * ARR_10Khz);
    foc->htim->Instance->CCR2 = (uint16_t)(tv * ARR_10Khz);
    foc->htim->Instance->CCR3 = (uint16_t)(tw * ARR_10Khz);
}

float _foc_value_limit( float value , float max , float min ){
	if( value > max )
		return max;
	else if( value < min )
		return min;
	else
		return value;
}
void _foc_delay(uint32_t time){
	uint32_t i;
	while(time--){
		i = time;
		while(i--);
	}
}