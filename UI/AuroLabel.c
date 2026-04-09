
#include "AuroLabel.h"
#include "lcd_bsp_drv.h"
#include "LcdEvent.h"

void AuroLabel_draw_str( AuroLabel_Info label ){
	uint8_t *fontdata;
    int pos_x,pos_y;
    int ofs_y;
    const char *str_tmp = label.str;
    pos_x = label.x;
    pos_y = label.y;
	while (*str_tmp != '\0') {
		if ((*str_tmp & 0x80) == 0) {
			fontdata = getfontData( &label.font , *str_tmp);
			ofs_y = label.font.line_height - label.font.font_h - label.font.fontofs_y + 1;
		} else if ((*str_tmp & 0xe0) == 0xe0) {
			uint32_t unicode_letter;
			char data[3];
			data[0] = *str_tmp;
			str_tmp++;
			data[1] = *str_tmp;
			str_tmp++;
			data[2] = *str_tmp;
			//utf8 -> unicode
			char UP = (data[0] << 4) + ((data[1] >> 2) & 0x0f);
			char Low = (data[2] & 0x7F) + ((data[1] & 0x03) << 6);
			unicode_letter = (UP << 8) + Low;
			fontdata = getfontData( &label.font , unicode_letter);
			ofs_y = label.font.line_height - label.font.font_h - label.font.fontofs_y;
		}
		//_AuroLabel_draw_fontdata( pos_x ,pos_y + ofs_y , label , fontdata );
		if( *str_tmp == '-')
			pos_y = pos_y - label.font.line_height / 4;
		_AuroLabel_draw_fontdata( pos_x ,pos_y  , label , fontdata );
		pos_x += label.font.fontadv_w;
		pos_y = label.y;
		str_tmp++;
	}
}
void _AuroLabel_draw_fontdata( int x, int y , AuroLabel_Info label , uint8_t *buf ){	
	uint16_t i , j, k ,start_line;
	uint16_t of = label.font.line_height / 6; //测试值
	uint16_t font_buff[ label.font.line_height * label.font.font_w ];
	start_line = label.font.line_height - label.font.font_h;
	for( i = 0 ; i < label.font.line_height ; i++ ){
		if( i < (start_line - of))
			for( j = 0 ; j < label.font.font_w ; j++)
				font_buff[ i * label.font.font_w + j ] = label.sel_color;
		else if( i >= (label.font.line_height - of))
			for( j = 0 ; j < label.font.font_w ; j++)
				font_buff[ i * label.font.font_w + j ] = label.sel_color;
		else{
			for( j = 0 ; j < label.font.font_w / 8; j++)
				for( k = 0 ;k < 8 ;k ++){
					char datass = buf[(i - start_line + of)* label.font.font_w/8 + j];
					if( datass & (0x80 >> k) )	
						font_buff[ i * label.font.font_w + j*8 + k] = label.color;	
					else
						font_buff[ i * label.font.font_w + j*8 + k] = label.sel_color;	
				}			
		}
	}
	if( x + label.font.font_w > lcd.LCD_W )
		return;
	if( y + label.font.font_h > lcd.LCD_H )
		return;
	
	if( x + label.font.font_w < 1 )
		return;
	if( y + label.font.font_h < 1 )
		return;
	LCD_bsp_draw_buff( &lcd , x , y , label.font.font_w , label.font.line_height , font_buff );
}