

#include "AuroFont.h"
#include "LCDEvent.h"
#include "eflash_bsp_drv.h"


x_header_t __g_xbf_hd = {
	.min = 0x0020,
	.max = 0x9fa0,
	.bpp = 1,
};   
uint8_t  buff[256];
uint8_t *__user_font_getdata(uint32_t offset, int size){
    //如字模保存在SPI FLASH, SPIFLASH_Read(__g_font_buf,offset,size);
    //如字模已加载到SDRAM,直接返回偏移地址即可如:return (uint8_t*)(sdram_fontddr+offset);
    if( size > 256)
        return buff;
	Eflash_bsp_read( &eflash , offset , buff , size );
    return buff;
}

//获取字符数据
uint8_t *getfontData(AuroraFONT_INFO *font_info,uint32_t unicode_letter){

    uint32_t of = (font_info->font_size == font_size_big) ? FONT_BIG_BASE_ADDR :
                  (font_info->font_size == font_size_middle) ? FONT_MIDDLE_BASE_ADDR : FONT_SMALL_BASE_ADDR; //不同字体的起始地址不同
    font_info->line_height = (font_info->font_size == font_size_big) ? FONT_BIG_HIGHT :
							 (font_info->font_size == font_size_middle) ? FONT_MIDDLE_HIGHT : FONT_SMALL_HIGHT; //不同字体的字高不同
    if( unicode_letter>__g_xbf_hd.max || unicode_letter<__g_xbf_hd.min ) {
        return NULL;
    }
    uint32_t unicode_offset = sizeof(x_header_t)+(  unicode_letter - __g_xbf_hd.min)*4 ;
    uint32_t *p_pos = (uint32_t *)__user_font_getdata(unicode_offset + of, 4);
    if( p_pos[0] != 0 ) {
        uint32_t pos = p_pos[0];
        glyph_dsc_t * gdsc = (glyph_dsc_t*)__user_font_getdata(pos + of, sizeof(glyph_dsc_t));
        font_info->font_w   = gdsc->box_w;
        font_info->font_h   = gdsc->box_h;
		font_info->font_len = ( gdsc->box_w * gdsc->box_h * __g_xbf_hd.bpp )  / 8;
        font_info->font_r   = gdsc->r;
        font_info->fontofs_x = gdsc->ofs_x;
        font_info->fontofs_y = gdsc->ofs_y;
        font_info->fontadv_w = gdsc->adv_w;
        font_info->font_bpp = __g_xbf_hd.bpp;
        return __user_font_getdata(pos+sizeof(glyph_dsc_t) + of,  font_info->font_len );
    }
    return NULL;
}


void delete_font_data(FONT_SIZE fsize){
	uint32_t addr = (fsize == font_size_big) ? FONT_BIG_BASE_ADDR :
                    (fsize == font_size_middle) ? FONT_MIDDLE_BASE_ADDR : FONT_SMALL_BASE_ADDR; //不同字体的起始地址不同
    uint8_t i;
    for( i = 0 ;i < 16 ; i++){
		Eflash_bsp_block_erase( &eflash , addr ); 
        addr += BLOCK_SIZE;
    }
}

void update_font_data(FONT_SIZE fsize , uint32_t offset , uint8_t *buff , uint16_t len){
	uint32_t addr = (fsize == font_size_big) ? FONT_BIG_BASE_ADDR :
                    (fsize == font_size_middle) ? FONT_MIDDLE_BASE_ADDR : FONT_SMALL_BASE_ADDR; //不同字体的起始地址不同
	addr += offset; 
	Eflash_bsp_write( &eflash , addr , buff , len );
}