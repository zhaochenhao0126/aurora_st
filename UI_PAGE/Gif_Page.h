#ifndef __GIF_PAGE_H_
#define __GIF_PAGE_H_


#include "AuroImage.h"
#include "encoderkey_bsp_drv.h"





#define MAX_GIF_IMAGE_NUM		75
#define ONE_GIF_IMAGE_SIZE		0x1AE00








void update_gif_image_page();

uint8_t deal_gif_page_event( EncoderKeyState key_state );






#endif