

#include "nrf24l01_bsp_drv.h"
#include "protocol.h"

void nrf24l01_bsp_init( AuroNRF24L01 *nrf24l01 ){
	_nrf24l01_bsp_ce_L( nrf24l01 );
	_nrf24l01_bsp_cs_H( nrf24l01 );
 
	nrf24l01->tx_addr[0] = 0x11;
	nrf24l01->tx_addr[1] = 0x12;
	nrf24l01->tx_addr[2] = 0x13;
	nrf24l01->tx_addr[3] = 0x14;
	nrf24l01->tx_addr[4] = 0x15;
		
	nrf24l01->rx_addr[0] = 0x11;
	nrf24l01->rx_addr[1] = 0x12;
	nrf24l01->rx_addr[2] = 0x13;
	nrf24l01->rx_addr[3] = 0x14;
	nrf24l01->rx_addr[4] = 0x15;	
}



void _nrf24l01_bsp_set_spi_mode( AuroNRF24L01 *nrf24l01 ){
	if (HAL_SPI_DeInit( nrf24l01->hspi ) != HAL_OK)
    {
        while( 1 )
            usb_printf("eflash spi deinit error\r\n");
    }

    nrf24l01->hspi->Instance = nrf24l01->hspi->Instance;
    nrf24l01->hspi->Init.Mode = SPI_MODE_MASTER;
    nrf24l01->hspi->Init.Direction = SPI_DIRECTION_2LINES;
    nrf24l01->hspi->Init.DataSize = SPI_DATASIZE_8BIT;
    nrf24l01->hspi->Init.CLKPolarity = SPI_POLARITY_LOW;
    nrf24l01->hspi->Init.CLKPhase = SPI_PHASE_1EDGE;
    nrf24l01->hspi->Init.NSS = SPI_NSS_SOFT;
    nrf24l01->hspi->Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_32;
    nrf24l01->hspi->Init.FirstBit = SPI_FIRSTBIT_MSB;
    nrf24l01->hspi->Init.TIMode = SPI_TIMODE_DISABLE;
    nrf24l01->hspi->Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    nrf24l01->hspi->Init.CRCPolynomial = 10;
	
    if (HAL_SPI_Init(nrf24l01->hspi) != HAL_OK)
    {
		    while( 1 )
            usb_printf("nrf24l01 spi deinit error\r\n");
    }
}
void _nrf24l01_bsp_cs_H( AuroNRF24L01 *nrf24l01 ){
	HAL_GPIO_WritePin( nrf24l01->CS_Port , nrf24l01->CS_Pin , GPIO_PIN_SET );
}
void _nrf24l01_bsp_cs_L( AuroNRF24L01 *nrf24l01 ){
	HAL_GPIO_WritePin( nrf24l01->CS_Port , nrf24l01->CS_Pin , GPIO_PIN_RESET );
}
void _nrf24l01_bsp_ce_H( AuroNRF24L01 *nrf24l01 ){
	HAL_GPIO_WritePin( nrf24l01->CE_Port , nrf24l01->CE_Pin , GPIO_PIN_SET );
}
	
void _nrf24l01_bsp_ce_L( AuroNRF24L01 *nrf24l01 ){
	HAL_GPIO_WritePin( nrf24l01->CE_Port , nrf24l01->CE_Pin , GPIO_PIN_RESET );
}

void _nrf24l01_bsp_read( AuroNRF24L01 *nrf24l01 , uint8_t reg , uint8_t *data , uint8_t len){
	uint8_t status;
	_nrf24l01_bsp_set_spi_mode( nrf24l01 );
	HAL_SPI_TransmitReceive( nrf24l01->hspi , &reg , &status , 1 , 0xffff);
    _nrf24l01_bsp_cs_L( nrf24l01 );
    HAL_SPI_TransmitReceive( nrf24l01->hspi , &reg , &status , 1 , 0xffff);
    HAL_SPI_Receive( nrf24l01->hspi , data , len , 0xffff);
    _nrf24l01_bsp_cs_H( nrf24l01 );
}
void _nrf24l01_bsp_write( AuroNRF24L01 *nrf24l01 , uint8_t reg , uint8_t *data , uint8_t len){
	_nrf24l01_bsp_set_spi_mode( nrf24l01 );
	HAL_SPI_Transmit( nrf24l01->hspi , &reg , 1 , 0xffff );
    _nrf24l01_bsp_cs_L( nrf24l01 );
    HAL_SPI_Transmit( nrf24l01->hspi , &reg , 1 , 0xffff );
    HAL_SPI_Transmit( nrf24l01->hspi , data , len , 0xffff );
    _nrf24l01_bsp_cs_H( nrf24l01 );
}

uint8_t nrf24l01_bsp_self_test( AuroNRF24L01 *nrf24l01 ){
	uint8_t data[5] , i;
	_nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG + NRF_TX_ADDR ,nrf24l01->tx_addr , 5);
	_nrf24l01_bsp_read( nrf24l01 ,NRF_TX_ADDR ,data , 5);
	for( i = 0 ; i < 5 ; i++){
		if( data[i] != nrf24l01->tx_addr[i])
			return DISABLE;
	}
	return ENABLE;
}

void nrf24l01_bsp_set_tx_mode( AuroNRF24L01 *nrf24l01 ){
    uint8_t data;
    _nrf24l01_bsp_ce_L( nrf24l01 );
	HAL_Delay(1);
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG+NRF_TX_ADDR ,nrf24l01->tx_addr , NRF_TX_ADR_WIDTH);//写TX节点地址
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG+NRF_RX_ADDR_P0 , nrf24l01->rx_addr , NRF_RX_ADR_WIDTH);
    //设置TX节点地址,主要为了使能ACK
    data = 0x01;
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG+NRF_EN_AA , &data , 1 );     //使能通道0的自动应答
    data = 0x01;
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG+NRF_EN_RXADDR , &data , 1 ); //使能通道0的接收地址
    data = 0x8f;
    _nrf24l01_bsp_write( nrf24l01, NRF_WRITE_REG+NRF_SETUP_RETR , &data , 1) ;
    //设置自动重发间隔时间:250*8us + 86us;最大自动重发次数:15次
    data = 0x10;
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG+NRF_RF_CH , &data , 1 );       //设置RF通道为40
    data = 0x03;
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG+NRF_RF_SETUP , &data , 1 );
    //设置TX发射参数,0db增益,2Mbps,低噪声增益开启
    data = 0x0e;
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG+NRF_CONFIG , &data , 1 );
    //配置基本工作模式的参数;PWR_UP,EN_CRC,16BIT_CRC,接收模式,开启所有中断
    _nrf24l01_bsp_ce_H( nrf24l01 );
    HAL_Delay(50);
}
void nrf24l01_bsp_set_rx_mode( AuroNRF24L01 *nrf24l01 ){
    uint8_t data;
    _nrf24l01_bsp_ce_L( nrf24l01 );
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG +NRF_RX_ADDR_P0 , nrf24l01->rx_addr , NRF_RX_ADR_WIDTH );
    data = 0x01;
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG+NRF_EN_AA , &data , 1 );    	//使能通道0的自动应答
    data = 0x01;
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG+NRF_EN_RXADDR , &data , 1 );	//使能通道0的接收地址
    data = 0x10;
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG+NRF_RF_CH , &data , 1 );	    	//设置RF通信频率
    data = NRF_RX_PLOAD_WIDTH;
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG+NRF_RX_PW_P0 , &data , 1 );//选择通道0的有效数据宽度
    data = 0x03;
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG+NRF_RF_SETUP , &data , 1 );
    //设置TX发射参数,0db增益,2Mbps,低噪声增益开启
    data = 0x0f;
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG+NRF_CONFIG , &data , 1 );
    //配置基本工作模式的参数;PWR_UP,EN_CRC,16BIT_CRC,接收模式
    _nrf24l01_bsp_ce_H( nrf24l01 );
    HAL_Delay(50);
}

uint8_t nrf24l01_send_packet( AuroNRF24L01 *nrf24l01 , uint8_t *txbuf){
	if( nrf24l01->mode != NRF24L01_MODE_SEND )
		return 0xff;
    uint8_t sta;
    _nrf24l01_bsp_ce_L( nrf24l01 );
    HAL_Delay(1);
    _nrf24l01_bsp_write( nrf24l01 , NRF_WR_TX_PLOAD , txbuf , NRF_TX_PLOAD_WIDTH );//写数据到TX BUF  24个字节
    _nrf24l01_bsp_ce_H( nrf24l01 );


    while( HAL_GPIO_ReadPin(NRF_24L01_IRQ_GPIO_Port,NRF_24L01_IRQ_Pin) !=0){
       // usb_printf("IRQ %d\r\n",HAL_GPIO_ReadPin(NRF24L01L_IRQ_GPIO_Port,NRF24L01L_IRQ_Pin));
    };//等待发送完成
    _nrf24l01_bsp_read( nrf24l01 , NRF_STATUS , &sta  ,1 );  //读取状态寄存器的值
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG+NRF_STATUS , &sta , 1 ); //清除TX_DS或MAX_RT中断标志
    if(sta&NRF_MAX_TX)//达到最大重发次数
    {
        uint8_t data = 0xff;
        _nrf24l01_bsp_write( nrf24l01 , NRF_FLUSH_TX , &data , 1 );//清除TX FIFO寄存器
        return NRF_MAX_TX;
    }
    if(sta&NRF_TX_OK)//发送完成
    {
        return NRF_TX_OK;
    }
    return 0xff;//其他原因发送失败
}

uint8_t nrf24l01_recv_packet( AuroNRF24L01 *nrf24l01 , uint8_t *rxbuf ){
    uint8_t sta;
    _nrf24l01_bsp_read( nrf24l01 , NRF_STATUS , &sta , 1 );  //读取状态寄存器的值
    _nrf24l01_bsp_write( nrf24l01 , NRF_WRITE_REG+NRF_STATUS , &sta , 1 ); //清除TX_DS或MAX_RT中断标志
    if(sta&NRF_RX_OK)//接收到数据
    {
        uint8_t data = 0xff;
        _nrf24l01_bsp_read( nrf24l01 , NRF_RD_RX_PLOAD , rxbuf , NRF_RX_PLOAD_WIDTH );//读取数据
        _nrf24l01_bsp_write( nrf24l01 , NRF_FLUSH_RX , &data , 1 );//清除RX FIFO寄存器
        return 0;
    }
    return 1;//没收到任何数据
}

