
#include "protocol.h"
#include "AuroFOCCOMM.h"
#include "AuroCarCOMM.h"
#include "AuroUICOMM.h"


#include "usbd_cdc_if.h"
#include "MotorEvent.h"
#include "LcdEvent.h"
#include "nrf24l01_bsp_drv.h"

PROTOCOL_CTRL protocol_ctrl;
PROTOCOL_STATUS protocol_status = inst_status;
void package_init(){
	protocol_ctrl.send_type = usb_cdc_type;   //数据发送模式为 usb虚拟串口
	
	protocol_ctrl.usb_cdc.len = 0;
	protocol_ctrl.usb_cdc.package_curr_len = 0;
	protocol_ctrl.usb_cdc.package_flag = 0;
	protocol_ctrl.usb_cdc.package_valid = 0;
	
	protocol_ctrl.nrf24l01.len = 0;
	protocol_ctrl.nrf24l01.package_curr_len = 0;
	protocol_ctrl.nrf24l01.package_flag = 0;
	protocol_ctrl.nrf24l01.package_valid = 0;
	
	protocol_ctrl.can.len = 0;
	protocol_ctrl.can.package_curr_len = 0;
	protocol_ctrl.can.package_flag = 0;
	protocol_ctrl.can.package_valid = 0;
	
}
void package_pre_analysis( COMM_INFO * info ){
	uint16_t i , j;
	if( info->len == 0 )
		return;
	 if( info->package_flag == DISABLE ){
        for( i = 0 ; i < info->len ; i++){
			
            if( info->rx_buff[ i ] == 0xDE ){
                if( i + PACKAGE_SIZE <= info->len ){
                    for( j = 0 ; j < PACKAGE_SIZE ; j++ )
                        info->package_buff[j] = info->rx_buff[ i + j];
                    info->package_valid = ENABLE;
					package_rx_buff_clear( info , i + PACKAGE_SIZE );
                    return ;
                }
                else{
                    info->package_flag = ENABLE;
                    for( j = i ; j < info->len ; j++ ){
                        info->package_buff[ info->package_curr_len ] = info->rx_buff[j];
                        info->package_curr_len += 1;
                    }
					package_rx_buff_clear( info , info->package_curr_len );
                }
            }
        }
    }
    else {
        uint16_t temp = 0;
        for( i = 0 ; i < info->len ; i++){
            info->package_buff[ info->package_curr_len ] = info->rx_buff[i];
            info->package_curr_len += 1;
            temp += 1;
            if( info->package_curr_len == PACKAGE_SIZE){
                info->package_flag = DISABLE;
                info->package_curr_len = 0;
                info->package_valid = ENABLE; 
				package_rx_buff_clear( info , temp );
                return ;
            }
        }
       package_rx_buff_clear( info , temp );
    }
    return ;
}
void package_rx_buff_clear( COMM_INFO * info , uint16_t clear_len){
	if( clear_len >= COMM_RX_BUFF_SIZE || clear_len >= info->len )
        info->len = 0;
    else{
        uint16_t i;
        for( i = clear_len ; i < info->len ; i++ )
            info->rx_buff[ i - clear_len ] = info->rx_buff[i];
        info->len -= clear_len; 
    }
}
COMM_MSG_PACKAGE char_to_package( COMM_INFO * info ){
	COMM_MSG_PACKAGE package;
	
	package.head  		  = info->package_buff[0];
	package.func1 	      = info->package_buff[1];
	package.func2         = info->package_buff[2];
	package.func3         = info->package_buff[3];
	package.data1.data[0] = info->package_buff[4];
	package.data1.data[1] = info->package_buff[5];
	package.data1.data[2] = info->package_buff[6];
	package.data1.data[3] = info->package_buff[7];
	package.data2.data[0] = info->package_buff[8];
	package.data2.data[1] = info->package_buff[9];
	package.data2.data[2] = info->package_buff[10];
	package.data2.data[3] = info->package_buff[11];
	package.data3.data[0] = info->package_buff[12];
	package.data3.data[1] = info->package_buff[13];
	package.data3.data[2] = info->package_buff[14];
	package.data3.data[3] = info->package_buff[15];
	package.data4.data[0] = info->package_buff[16];
	package.data4.data[1] = info->package_buff[17];
	package.data4.data[2] = info->package_buff[18];
	package.data4.data[3] = info->package_buff[19];
	package.motor_id      = (info->package_buff[20] << 8) + info->package_buff[21];
	package.id     	      = info->package_buff[22];
	package.tail          = info->package_buff[23];
	
	return package;
}
void package_to_char( COMM_MSG_PACKAGE package , uint8_t *data ){
	data[0] = package.head;
	data[1]   = package.func1; 	      
	data[2]   = package.func2;         
	data[3]   = package.func3;         
	data[4]   = package.data1.data[0]; 
	data[5]   = package.data1.data[1]; 
	data[6]   = package.data1.data[2]; 
	data[7]   = package.data1.data[3]; 
	data[8]   = package.data2.data[0]; 
	data[9]   = package.data2.data[1]; 
	data[10]  = package.data2.data[2];
	data[11]  = package.data2.data[3];
	data[12]  = package.data3.data[0];
	data[13]  = package.data3.data[1];
	data[14]  = package.data3.data[2];
	data[15]  = package.data3.data[3];
	data[16]  = package.data4.data[0];
	data[17]  = package.data4.data[1];
	data[18]  = package.data4.data[2];
	data[19]  = package.data4.data[3];
	data[20]  = package.motor_id >> 8;
	data[21]  = package.motor_id & 0xff;
	data[22]  = package.id;
	data[23]  = package.tail;
}
void package_analysis( COMM_INFO  *info ){
	if( protocol_status == inst_status ){
		COMM_MSG_PACKAGE package;
		package_pre_analysis( info );
		if( info->package_valid == ENABLE ){
			info->package_valid = DISABLE;
			package = char_to_package( info );
		}
		else
			return;
		switch( package.func1){
			case 0x1A: AuroFOC_Recv_Data( package )	; break;   //FOC inst
			case 0x2A: AuroCar_Recv_Data( package ) ; break;   //car inst
			case 0x8A: AuroUI_Recv_Data( package ) ; package_rx_buff_clear( info , info->len );break;   //ui inst
		}
	}
	else if( protocol_status == file_status ){
		AuroUI_Recv_RealData( info->rx_buff , info->len );
		package_rx_buff_clear( info , info->len );
	}
}


//package send
uint8_t data[24];
void package_send( COMM_MSG_PACKAGE package , COMM_SEND_TYPE send_type ){
	package_to_char( package , data);
	if( send_type == usb_cdc_type ){
		CDC_Transmit_FS(data, sizeof(data));
	}
	else if( send_type == nrf24l01_type ){
		nrf24l01_send_packet( &nrf24l01 , data);
	}
		
}