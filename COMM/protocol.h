#ifndef __PROTOCOL_H_
#define __PROTOCOL_H_

#include "main.h"


#define PACKAGE_SIZE	24
#define COMM_RX_BUFF_SIZE	512

typedef union float_uint32_int_char{
    char  data[4];
    float f;
    uint32_t u32_data;
    int32_t  i32_data;
}float_uint32_int_char;

typedef volatile struct COMM_MSG_PACKAGE{
    uint8_t head;
    uint8_t func1;
    uint8_t func2;
    uint8_t func3;
    union float_uint32_int_char data1;
    union float_uint32_int_char data2;
    union float_uint32_int_char data3;
    union float_uint32_int_char data4;
    uint16_t motor_id;
    uint8_t  id;
    uint8_t tail;
}COMM_MSG_PACKAGE;

typedef enum COMM_SEND_TYPE{
	usb_cdc_type = 0,
	nrf24l01_type,
	can_type,
}COMM_SEND_TYPE;

typedef enum COMM_STATUS_TYPE{
	CMD_STATUS = 0,
	DATA_STATUS,
}COMM_STATUS_TYPE;

typedef enum POLL_PACKAGE_TYPE{
	POLL_PACKAGE_TYPE_NONE = 0,
	POLL_PACKAGE_TYPE_IaIbIc,
	POLL_PACKAGE_TYPE_IqId,
	POLL_PACKAGE_TYPE_Speed,
	POLL_PACKAGE_TYPE_Position,
	
	POLL_PACKAGE_TYPE_Posture,
	POLL_PACKAGE_TYPE_Acc,
	POLL_PACKAGE_TYPE_Gyro,
}POLL_PACKAGE_TYPE;


typedef struct COMM_INFO{
	COMM_STATUS_TYPE type;
	uint8_t  rx_buff[COMM_RX_BUFF_SIZE];
	uint16_t len;
	uint8_t  package_buff[24];
	uint8_t  package_curr_len;
	uint8_t  package_flag;
	uint8_t  package_valid;
}COMM_INFO;

typedef struct PROTOCOL_CTRL{
	COMM_SEND_TYPE send_type;
	COMM_INFO  usb_cdc;
	COMM_INFO  nrf24l01;
	COMM_INFO  can;
	
	uint8_t poll_motor_id;
	POLL_PACKAGE_TYPE poll_type;
}PROTOCOL_CTRL;


typedef enum PROTOCOL_STATUS{
	inst_status,			//指令状态
	file_status,			//文件接收状态
}PROTOCOL_STATUS;


void package_init();

void package_pre_analysis( COMM_INFO * info );
void package_rx_buff_clear( COMM_INFO * info , uint16_t clear_len);
void package_analysis( COMM_INFO  *info );

COMM_MSG_PACKAGE char_to_package( COMM_INFO * info );
void package_to_char( COMM_MSG_PACKAGE package , uint8_t *data );
void package_send( COMM_MSG_PACKAGE package , COMM_SEND_TYPE send_type );

extern PROTOCOL_CTRL protocol_ctrl;
extern PROTOCOL_STATUS protocol_status;
#endif