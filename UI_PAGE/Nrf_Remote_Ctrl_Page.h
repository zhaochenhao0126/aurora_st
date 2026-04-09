
#ifndef __NRF_REMOTE_CTRL_PAGE_H_
#define __NRF_REMOTE_CTRL_PAGE_H_


#include "AuroImage.h"
#include "encoderkey_bsp_drv.h"


void nrf_remote_ctrl_page_load();
uint8_t deal_nrf_remote_ctrl_page_event( EncoderKeyState key_state );


void update_nrf_ctrl_state();


#endif