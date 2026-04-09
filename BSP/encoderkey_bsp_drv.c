

#include "encoderkey_bsp_drv.h"


EncoderKeyState key_state;
uint32_t        key_tick;
uint8_t 		dclick_flag;
uint8_t 		ec_flag;

 //è·å–æŒ‰é”®çš„çŠ¶æ€
EncoderKeyState get_key_state(){
	EncoderKeyState state;
  //  if( key_state == EncoderKey_Click){
	//   if(((int32_t)HAL_GetTick() - (int32_t)key_tick < 1500 || (int32_t)key_tick - (int32_t)HAL_GetTick() > 1500))
//		   return EncoderKey_None;
 //   }
    state = key_state;
    key_state = EncoderKey_None;
    return state;
}    


void EncoderKey_EXTI_Callback(uint16_t GPIO_Pin){
  //°´¼ü
    if( GPIO_Pin == EC_KEY_Pin){
        if(HAL_GPIO_ReadPin(EC_KEY_GPIO_Port,EC_KEY_Pin) == 0) {
//            if (HAL_GetTick() - key_tick < 300)
//                dclick_flag = 1;
//            else
//                dclick_flag = 0;
//            key_tick = HAL_GetTick();
        }
        else{
//            if( HAL_GetTick() - key_tick > 2300)   //³¤°´
//                key_state = EncoderKey_LClick;
//            else if(HAL_GetTick() - key_tick  > 15){
                key_state = (dclick_flag == 0)? EncoderKey_Click : EncoderKey_DClick;
            }
            dclick_flag = 0;
//        }
    }
    else if( GPIO_Pin == EC_AR_Pin){ //Ğı×ª¼ì²â
        if( ec_flag == 0){
            if( HAL_GPIO_ReadPin(EC_AR_GPIO_Port,EC_AR_Pin) == 1)   //Ïû³ıÎó²î,·ÀÖ¹ÎóÅĞ
                ec_flag = 0;
            else  if( HAL_GPIO_ReadPin(EC_BR_GPIO_Port,EC_BR_Pin) == 1)
                ec_flag = 1;
            else
                ec_flag = 2;
        }
        else{
            if( HAL_GPIO_ReadPin(EC_AR_GPIO_Port,EC_AR_Pin) == 0) //Ïû³ıÎó²î,·ÀÖ¹ÎóÅĞ
                ;//ec_flag = 0;
            else if( ec_flag == 1 && HAL_GPIO_ReadPin(EC_BR_GPIO_Port,EC_BR_Pin) == 0)
                key_state = EncoderKey_Right;
            else if(ec_flag == 2 && HAL_GPIO_ReadPin(EC_BR_GPIO_Port,EC_BR_Pin) == 1)
                key_state = EncoderKey_Left;
            ec_flag = 0;
        }
    }


}