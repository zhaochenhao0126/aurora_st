

#ifndef __AURORAFONT_H_
#define __AURORAFONT_H_

#include "main.h"

#define BG_COLOR			0xFFFF



//字体一 22
#define FONT_BIG_BASE_ADDR  0x000000   //22
#define FONT_BIG_SIZE       0x100000   //1M
#define FONT_BIG_HIGHT      39
//字体二 18
#define FONT_MIDDLE_BASE_ADDR  FONT_BIG_BASE_ADDR + FONT_BIG_SIZE   //18
#define FONT_MIDDLE_SIZE       0x100000   //1M
#define FONT_MIDDLE_HIGHT      31
//字体三 14
#define FONT_SMALL_BASE_ADDR  FONT_MIDDLE_BASE_ADDR + FONT_MIDDLE_SIZE   //14
#define FONT_SMALL_SIZE       0x100000   //1M
#define FONT_SMALL_HIGHT      26

typedef struct{
	uint16_t min;
	uint16_t max;
	uint8_t  bpp;
	uint8_t  reserved[3];
}x_header_t;
typedef struct{
	uint32_t pos;
}x_table_t;
typedef struct{
	uint8_t adv_w;  /**< 字符宽度，在此宽度之后绘制下一个字形。8.4 format(存储real_value * 16)。**/
	uint8_t box_w;  /**< 字模宽度                Width of the glyph's bounding box*/
	uint8_t box_h;  /**< 字模高度                Height of the glyph's bounding box*/
	int8_t  ofs_x;  /**< 字模水平方向偏移（右边为正向）      x offset of the bounding box*/
	int8_t  ofs_y;  /**< 字模竖直方向偏移（上边为正向）（当字符需要在基线以下显示时使用这个参数让字模下沉）y offset of the bounding box. Measured from the top of the line*/
	uint8_t r;
}glyph_dsc_t;


typedef enum FONT_SIZE{
	font_size_big = 0,
	font_size_middle = 1,
	font_size_small = 2
}FONT_SIZE;
	
typedef struct AuroraFONT_INFO{
	FONT_SIZE font_size;
	uint16_t line_height;
	uint8_t font_w;
	uint8_t font_h;
	uint16_t font_len;
	uint8_t	font_r;   
	uint8_t	fontofs_x;
	uint8_t	fontofs_y;
	uint8_t	fontadv_w;
	uint8_t	font_bpp; 
}AuroraFONT_INFO;


uint8_t *__user_font_getdata(uint32_t offset, int size);
uint8_t *getfontData(AuroraFONT_INFO *font_info,uint32_t unicode_letter);






void     delete_font_data(FONT_SIZE fsize);
void     update_font_data(FONT_SIZE fsize , uint32_t offset , uint8_t *buff , uint16_t len);















#endif