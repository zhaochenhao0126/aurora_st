#ifndef __AUROCARPARAMMANAGE_H_ 
#define __AUROCARPARAMMANAGE_H_

#include "main.h"
#include "eflash_bsp_drv.h"
#include "AuroCar.h"
                                    
#define AuroCarParam_eFlash_Addr	0x800000
#define AuroCarParam_eFlash_Size	SECTOR_SIZE


void AuroCarParamSave( AuroCar *car );
void AuroCarParamLoad( AuroCar *car );




#endif