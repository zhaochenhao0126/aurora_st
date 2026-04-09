
#ifndef __AURORALABEL_H_
#define __AURORALABEL_H_

#include "main.h"
#include "AuroFont.h"
typedef struct AuroLabel_Info{
	int x;	//起始位置X
	int y;	//起始位置Y
	uint16_t color; //字体颜色
	uint16_t sel_color;    //被选中颜色
	AuroraFONT_INFO font; //字体信息
	char str[50];		//文件数据
}AuroLabel_Info;

void AuroLabel_draw_str( AuroLabel_Info label );
void _AuroLabel_draw_fontdata( int x, int y , AuroLabel_Info label , uint8_t *buf );
#endif