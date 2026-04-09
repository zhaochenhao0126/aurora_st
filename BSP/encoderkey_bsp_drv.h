#ifndef __ENCODERKEY_BSP_DRV_H_
#define __ENCODERKEY_BSP_DRV_H_

#include "main.h"

//EncoderKey ×´Ì¬
typedef enum EncoderKeyState{
    EncoderKey_None = 0,
    EncoderKey_Click,       //µ¥»÷
    EncoderKey_LClick,      //³¤°´
    EncoderKey_DClick,      //Ë«»÷
    EncoderKey_Left,        //×ó±ß
    EncoderKey_Right        //ÓÒ±ß
}EncoderKeyState;

EncoderKeyState get_key_state();  //»ñÈ¡°´¼ü×´Ì¬
void EncoderKey_EXTI_Callback(uint16_t GPIO_Pin);
#endif
