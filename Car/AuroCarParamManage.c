
#include "AuroCarParamManage.h"
#include "LcdEvent.h"

void AuroCarParamSave( AuroCar *car ){
	uint8_t buf[AuroCarParam_eFlash_Size];
	
	
	
	
	
	while( eflash.hspi->State != HAL_SPI_STATE_READY );
	while(HAL_DMA_GetState(eflash.hspi->hdmarx) != HAL_DMA_STATE_READY);
	while(HAL_DMA_GetState(eflash.hspi->hdmatx) != HAL_DMA_STATE_READY);
	Eflash_bsp_sector_erase( &eflash , AuroCarParam_eFlash_Addr );    
	Eflash_bsp_write( &eflash , AuroCarParam_eFlash_Addr , buf , AuroCarParam_eFlash_Size);

}
void AuroCarParamLoad( AuroCar *car ){
	uint8_t buf[AuroCarParam_eFlash_Size];
	//load car info
	while( eflash.hspi->State != HAL_SPI_STATE_READY );
	while(HAL_DMA_GetState(eflash.hspi->hdmarx) != HAL_DMA_STATE_READY);
	while(HAL_DMA_GetState(eflash.hspi->hdmatx) != HAL_DMA_STATE_READY);
	Eflash_bsp_read( &eflash , AuroCarParam_eFlash_Addr , buf , AuroCarParam_eFlash_Size);
}