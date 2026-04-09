#ifndef __PHOTO_PAGE_H_ 
#define __PHOTO_PAGE_H_


#include "AuroImage.h"
#include "encoderkey_bsp_drv.h"





#define MAX_PHOTO_IMAGE_NUM		9
#define ONE_PHOTO_IMAGE_SIZE	0x1AE00





void photo_page_next();
void photo_page_prev();






uint8_t deal_photo_page_event( EncoderKeyState key_state );









#endif
