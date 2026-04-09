
#include "AuroImage.h"
#include "eflash_bsp_drv.h"
#include "LcdEvent.h"





void delete_logo_image(){
	uint32_t addr = LOGO_IMAGE_BASE_ADDR;
    uint8_t i;
    for( i = 0 ;i < 16 ; i++){
		Eflash_bsp_block_erase( &eflash , addr ); 
        addr += BLOCK_SIZE;
    }
}

void update_logo_image( uint32_t offset , uint8_t *buff , uint16_t len){
	uint32_t addr = LOGO_IMAGE_BASE_ADDR;
	addr += offset; 
	Eflash_bsp_write( &eflash , addr , buff , len );
}



void delete_gif_image(){
	uint32_t addr = GIF_IMAGE_BASE_ADDR;
    uint8_t i;
    for( i = 0 ;i < 16 * 8 ; i++){
		Eflash_bsp_block_erase( &eflash , addr ); 
        addr += BLOCK_SIZE;
    }
}
void update_gif_image( uint32_t offset , uint8_t *buff , uint16_t len ){
	uint32_t addr = GIF_IMAGE_BASE_ADDR;
	addr += offset; 
	Eflash_bsp_write( &eflash , addr , buff , len );
}



void delete_photo_image(){
	uint32_t addr = PHOTO_IMAGE_BASE_ADDR;
    uint8_t i;
    for( i = 0 ;i < 16 * 2 ; i++){
		Eflash_bsp_block_erase( &eflash , addr ); 
        addr += BLOCK_SIZE;
    }
}
void update_photo_image( uint32_t offset , uint8_t *buff , uint16_t len){
	uint32_t addr = PHOTO_IMAGE_BASE_ADDR;
	addr += offset; 
	Eflash_bsp_write( &eflash , addr , buff , len );
}