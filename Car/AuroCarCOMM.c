
#include "AuroCarCOMM.h"
#include "AuroCar.h"


void AuroCar_Recv_Data( COMM_MSG_PACKAGE package ){
	
	if((package.func2 & (char)0xF0) == (char)0x00 ){
		switch ( package.func2) {
            case 0x00: car_balance_pid_param( package ); break;  //小车平衡PID
            case 0x01: car_speed_pid_param( package );break; //小车速度PID
			case 0x02: car_diversion_pid_param( package );break; //小车转向PID
        }
	
	}
	else if((package.func2 & (char)0xF0) == (char)0x10 ){
        switch ( package.func2) {
            case 0x10: car_posture_param( package ); break;  //上报小车姿态
            case 0x11: car_acc_param( package );break; //上报小车加速度
			case 0x12: car_gyro_param( package );break; //上报小车角速度
        }
    }
	else if((package.func2 & (char)0xF0) == (char)0x20 ){
        switch ( package.func2) {
            case 0x20: car_id_param( package ); break;  //上报小车ID
			case 0x21: car_speed_param( package ); break; //设置小车速度
			case 0x22: car_diversion_param( package ); break; //设置小车转向速度
			case 0x23: car_modeenter_param( package ); break; //设置小车进入平衡车模式
        }
    }
}




void car_balance_pid_param( COMM_MSG_PACKAGE package ){
	//写
	if( package.func3 == 0x01 ){
		if( package.motor_id == car.car_id ){
			car.balance_pid.P = package.data1.f;
			car.balance_pid.I = package.data2.f;
			car.balance_pid.D = package.data3.f;
			
		}
		else;
	//	package_send( package , usb_cdc_type );
	}
	else{ //度
		if( package.motor_id == car.car_id ){
			package.data1.f = car.balance_pid.P;
			package.data2.f = car.balance_pid.I;
			package.data3.f = car.balance_pid.D;
		}
		package_send( package , usb_cdc_type );
	}
}
void car_speed_pid_param( COMM_MSG_PACKAGE package ){
	//write
	if( package.func3 == 0x01 ){
		if( package.motor_id == car.car_id ){
			car.speed_pid.P = package.data1.f;
			car.speed_pid.I = package.data2.f;
			car.speed_pid.D = package.data3.f;
			
		}
		else;
	//	package_send( package , usb_cdc_type );
	}
	else{ //read
		if( package.motor_id == car.car_id ){
			package.data1.f = car.speed_pid.P;
			package.data2.f = car.speed_pid.I;
			package.data3.f = car.speed_pid.D;
		}
		package_send( package , usb_cdc_type );
	}
}
void car_diversion_pid_param( COMM_MSG_PACKAGE package ){
	//write
	if( package.func3 == 0x01 ){
		if( package.motor_id == car.car_id ){
			car.diversion_pid.P = package.data1.f;
			car.diversion_pid.I = package.data2.f;
			car.diversion_pid.D = package.data3.f;
			
		}
		else;
	//	package_send( package , usb_cdc_type );
	}
	else{ //read
		if( package.motor_id == car.car_id ){
			package.data1.f = car.diversion_pid.P;
			package.data2.f = car.diversion_pid.I;
			package.data3.f = car.diversion_pid.D;
		}
		package_send( package , usb_cdc_type );
	}
}



void car_posture_param( COMM_MSG_PACKAGE package ){
	//write
	if( package.func3 == 0x00 ){
		protocol_ctrl.poll_motor_id = package.motor_id;
		protocol_ctrl.poll_type = POLL_PACKAGE_TYPE_Posture;
	}
}
void car_acc_param( COMM_MSG_PACKAGE package ){
	//write
	if( package.func3 == 0x00 ){
		protocol_ctrl.poll_motor_id = package.motor_id;
		protocol_ctrl.poll_type = POLL_PACKAGE_TYPE_Acc;
	}
}
void car_gyro_param( COMM_MSG_PACKAGE package ){
	//write
	if( package.func3 == 0x00 ){
		protocol_ctrl.poll_motor_id = package.motor_id;
		protocol_ctrl.poll_type = POLL_PACKAGE_TYPE_Gyro;
	}
}



void car_id_param( COMM_MSG_PACKAGE package ){
	if( package.func3 == 0x00 ){
		package.data1.u32_data = ( car.car_id << 16 ) + 0xFFFF;
		package.data2.u32_data = 0xFFFFFFFF;
		package.data3.u32_data = 0xFFFFFFFF;
		package.data4.u32_data = 0xFFFFFFFF;	
		package_send( package , usb_cdc_type );
	}
}
void car_speed_param( COMM_MSG_PACKAGE package ){
	//write
	if( package.func3 == 0x01 ){
		if( package.motor_id == car.car_id ){
			car.car_speed = package.data1.f;
		}
		else;
	//	package_send( package , usb_cdc_type );
	}
	else{ //read
		if( package.motor_id == car.car_id ){
			package.data1.f = car.car_speed;
		}
		package_send( package , usb_cdc_type );
	}
}

void car_diversion_param( COMM_MSG_PACKAGE package ){
	//write
	if( package.func3 == 0x01 ){
		if( package.motor_id == car.car_id ){
			car.car_diversion_angle = package.data1.f;
		}
		else;
	}
	else {
		if( package.motor_id == car.car_id ){
			package.data1.f = car.car_diversion_angle;
		}
		package_send( package , usb_cdc_type );
	}
}

void car_modeenter_param( COMM_MSG_PACKAGE package ){
	//write
	if( package.func3 == 0x01 ){
		if( package.motor_id == car.car_id ){
			if( package.data1.u32_data == 0 )
				AuroCar_enter();
			else if( package.data1.u32_data == 1){
				AuroCar_exit();
			}
			else{
				AuroCar_WireLessControl();
			}
		}
		else;
		//package_send( package , usb_cdc_type );
	}
	
	
	
}

//轮询上报信息
void car_poll_send(){
    COMM_MSG_PACKAGE package;
	package.head = 0xDE;
	if( protocol_ctrl.poll_type == POLL_PACKAGE_TYPE_NONE )
		return;
	else if( protocol_ctrl.poll_type == POLL_PACKAGE_TYPE_Posture ){
		package.func1 = 0x2A;
		package.func2 = 0x10;
		package.func3 = 0x00;
		//if( protocol_ctrl.poll_motor_id == car.car_id ){
			package.data1.f = car.mpu6050.angle.roll;
			package.data2.f = car.mpu6050.angle.pitch;
			package.data3.f = car.mpu6050.angle.yaw;
			package.data4.f = car.mpu6050.angle.temp;
		//}
	//	else
		//	return;
	}
	else if( protocol_ctrl.poll_type == POLL_PACKAGE_TYPE_Acc ){
		package.func1 = 0x2A;
		package.func2 = 0x11;
		package.func3 = 0x00;
		if( protocol_ctrl.poll_motor_id == car.car_id ){
			package.data1.f = car.mpu6050.data.accx;
			package.data2.f = car.mpu6050.data.accy;
			package.data3.f = car.mpu6050.data.accz;
		}
		else
			return;
	}
	else if( protocol_ctrl.poll_type == POLL_PACKAGE_TYPE_Gyro ){
		package.func1 = 0x2A;
		package.func2 = 0x12;
		package.func3 = 0x00;
		if( protocol_ctrl.poll_motor_id == car.car_id ){
			package.data1.f = car.mpu6050.data.gyrox;
			package.data2.f = car.mpu6050.data.gyroy;
			package.data3.f = car.mpu6050.data.gyroz;
		}
		else
			return;
	}
	else
		return;
	package.id = 0x00;
	package.tail = 0xED;
	package_send( package , usb_cdc_type );

}