

#include "LcdEvent.h"
#include "encoderkey_bsp_drv.h"
#include "spi.h"
#include "AuroFOCCOMM.h"
#include "Page_Manage.h"
#include "AuroLabel.h"
#include "BootAnimation_Page.h"
#include "Page_Manage.h"


AuroLCD lcd;
Auroeflash eflash;
AuroNRF24L01 nrf24l01;
uint8_t	nrf24l01_recv_flag = 0;
void LcdEvent_Start(void){
	//init eflash
	eflash.hspi = &hspi1;
	eflash.CS_Port = FLASH_CS_GPIO_Port;
	eflash.CS_Pin  = FLASH_CS_Pin;
	Eflash_bsp_init( &eflash );
	
	//init nrf24l01 and set recv mode
	nrf24l01.hspi = &hspi1;
	nrf24l01.CS_Port = NRF24L01L_CS_GPIO_Port;
	nrf24l01.CS_Pin  = NRF24L01L_CS_Pin;
	nrf24l01.CE_Port = NRF24L01L_CE_GPIO_Port;
	nrf24l01.CE_Pin  = NRF24L01L_CE_Pin;
	nrf24l01.mode    = NRF24L01_MODE_RECV;
	nrf24l01_bsp_init( &nrf24l01 );
	nrf24l01_bsp_set_rx_mode(&nrf24l01);
	//init lcd screen
	lcd.hspi = &hspi1;
	lcd.CS_Port = LCD_CS_GPIO_Port;
	lcd.CS_Pin  = LCD_CS_Pin;
	lcd.RS_Port = LCD_RS_GPIO_Port;
	lcd.RS_Pin  = LCD_RS_Pin;
	lcd.RESET_Port = LCD_RESET_GPIO_Port;
	lcd.RESET_Pin = LCD_RESET_Pin;

	lcd.LCD_W = 320;
	lcd.LCD_H = 172;
	LCD_bsp_init(  &lcd );
	
	boot_start();  //开机动画
	LCD_bsp_draw_full( &lcd , BG_COLOR );



	
	
	page_manage_init();

}

//SPI_DMATransmitCplt
void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi) {
//    if (flag == 0) {
//        flag = 1;
//    } else {
//        // LCD_CS_H;  //发送完成 拉高CS
//        flag = 0;
//    }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
    //key 
    if( GPIO_Pin == EC_KEY_Pin || GPIO_Pin == EC_AR_Pin){
		EncoderKey_EXTI_Callback(GPIO_Pin);
		
    }
    if( GPIO_Pin == NRF_24L01_IRQ_Pin) { //nrf24l01 recv 
		nrf24l01_recv_flag = 1;
//		if( nrf24l01_recv_packet( &nrf24l01 , protocol_ctrl.nrf24l01.rx_buff ) == 0 )
//			protocol_ctrl.usb_cdc.len += NRF_RX_PLOAD_WIDTH;
//			package_analysis( &protocol_ctrl.usb_cdc );	
    }
}
