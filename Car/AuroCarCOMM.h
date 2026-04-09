
#ifndef __AUROCARCOMM_H_
#define __AUROCARCOMM_H_

#include "main.h"
#include "protocol.h"


void AuroCar_Recv_Data( COMM_MSG_PACKAGE package );

void car_balance_pid_param( COMM_MSG_PACKAGE package );
void car_speed_pid_param( COMM_MSG_PACKAGE package );
void car_diversion_pid_param( COMM_MSG_PACKAGE package );



void car_posture_param( COMM_MSG_PACKAGE package );
void car_acc_param( COMM_MSG_PACKAGE package );
void car_gyro_param( COMM_MSG_PACKAGE package );

void car_id_param( COMM_MSG_PACKAGE package );
void car_speed_param( COMM_MSG_PACKAGE package );
void car_diversion_param( COMM_MSG_PACKAGE package );
void car_modeenter_param( COMM_MSG_PACKAGE package );


void car_poll_send();
#endif