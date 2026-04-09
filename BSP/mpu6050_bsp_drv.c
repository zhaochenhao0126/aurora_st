
#include "mpu6050_bsp_drv.h"
#include "math.h"
#include "arm_math.h"
#include "inv_mpu.h"
#include "inv_mpu_dmp_motion_driver.h"
void MPU6050_bsp_init( AuroMPU6050 *mpu6050){
	uint16_t i;
	IIC_bsp_write( &mpu6050->iic , MPU6050Addr , PWR_MGMT_1 , 0x80 );
	HAL_Delay( 100 );
	IIC_bsp_write( &mpu6050->iic , MPU6050Addr, PWR_MGMT_1 , 0x02 ); //PLL，使用X轴陀螺作为参考
    IIC_bsp_write( &mpu6050->iic , MPU6050Addr, SMPLRT_DIV , 0x09 ); //10ms 采集一次
    IIC_bsp_write( &mpu6050->iic , MPU6050Addr, MPU_CONFIG , 0x03 );
    IIC_bsp_write( &mpu6050->iic , MPU6050Addr, GYRO_CONFIG , 0x18 );// gyro scale  ：+-2000°/s
    IIC_bsp_write( &mpu6050->iic , MPU6050Addr, ACCEL_CONFIG ,0x08 );// Accel scale ：+-4g (65536/4=16384 LSB/g)
	
	
	
	HAL_Delay(100);
	float gyrox_offset_sum = 0;
	float gyroy_offset_sum = 0;
	float gyroz_offset_sum = 0;
	
	float roll_offset_sum = 0;
	float pitch_offset_sum = 0;
	
	mpu6050->data.gyrox_offset = 0;
	mpu6050->data.gyroy_offset = 0;
	mpu6050->data.gyroz_offset = 0;
	
	mpu6050->angle.roll_offset = 0;
	mpu6050->angle.pitch_offset = 0;
	for( i = 0 ;i < 10 ; i++ ){
		MPU6050_bsp_read_angle(mpu6050);
		gyrox_offset_sum += mpu6050->data.gyrox;
		gyroy_offset_sum += mpu6050->data.gyroy;
		gyroz_offset_sum += mpu6050->data.gyroz;
		
		roll_offset_sum += mpu6050->angle.roll;
		pitch_offset_sum += mpu6050->angle.pitch;
		
	
	}
	mpu6050->data.gyrox_offset = gyrox_offset_sum / 10.0f;
	mpu6050->data.gyroy_offset = gyroy_offset_sum / 10.0f;
	mpu6050->data.gyroz_offset = gyroz_offset_sum / 10.0f;
	
	mpu6050->angle.roll_offset = roll_offset_sum / 10.0f;
	mpu6050->angle.pitch_offset = pitch_offset_sum / 10.0f;
}
#define q30  1073741824.0f
static signed char gyro_orientation[9] = { -1, 0, 0,
                                           0, -1, 0,
                                           0, 0, 1};
unsigned short inv_row_2_scale(const signed char *row)
{
    unsigned short b;

    if (row[0] > 0)
        b = 0;
    else if (row[0] < 0)
        b = 4;
    else if (row[1] > 0)
        b = 1;
    else if (row[1] < 0)
        b = 5;
    else if (row[2] > 0)
        b = 2;
    else if (row[2] < 0)
        b = 6;
    else
        b = 7;      // error
    return b;
}
unsigned short inv_orientation_matrix_to_scalar(
    const signed char *mtx)
{
    unsigned short scalar; 
    /*
       XYZ  010_001_000 Identity Matrix
       XZY  001_010_000
       YXZ  010_000_001
       YZX  000_010_001
       ZXY  001_000_010
       ZYX  000_001_010
     */

    scalar = inv_row_2_scale(mtx);
    scalar |= inv_row_2_scale(mtx + 3) << 3;
    scalar |= inv_row_2_scale(mtx + 6) << 6;

    return scalar;
}

uint8_t run_self_test(void)
{
	int result;
	//char test_packet[4] = {0};
	long gyro[3], accel[3]; 
	result = mpu_run_self_test(gyro, accel);
	if (result == 0x3) 
	{
		/* Test passed. We can trust the gyro data here, so let's push it down
		* to the DMP.
		*/
		float sens;
		unsigned short accel_sens;
		mpu_get_gyro_sens(&sens);
		gyro[0] = (long)(gyro[0] * sens);
		gyro[1] = (long)(gyro[1] * sens);
		gyro[2] = (long)(gyro[2] * sens);
		dmp_set_gyro_bias(gyro);
		mpu_get_accel_sens(&accel_sens);
		accel[0] *= accel_sens;
		accel[1] *= accel_sens;
		accel[2] *= accel_sens;
		dmp_set_accel_bias(accel);
		return 0;
	}else return 1;
}
int MPU6050_bsp_dmp_init( AuroMPU6050 *mpu6050){
	int result;
	struct int_param_s int_param;
	result = mpu_init(&int_param);
	if(result != 0 )
		return 1;
	result = mpu_set_sensors(INV_XYZ_GYRO|INV_XYZ_ACCEL);
	if(result != 0 )
		return 2;
	result=mpu_configure_fifo(INV_XYZ_GYRO | INV_XYZ_ACCEL);
	if(result != 0 )
		return 3;
	result = mpu_set_sample_rate(DEFAULT_MPU_HZ); // max 200
	if(result != 0 )
		return 4;
	result = dmp_load_motion_driver_firmware();
	if(result != 0 )
		return 5;
	result = dmp_set_orientation(inv_orientation_matrix_to_scalar(gyro_orientation));
	if(result != 0 )
		return 6;
	result = dmp_enable_feature(DMP_FEATURE_6X_LP_QUAT|DMP_FEATURE_TAP|	//狮變dmp佴艤
		    DMP_FEATURE_ANDROID_ORIENT|DMP_FEATURE_SEND_RAW_ACCEL|DMP_FEATURE_SEND_CAL_GYRO|
		    DMP_FEATURE_GYRO_CAL);
	if(result != 0 )
		return 7;
	result = dmp_set_fifo_rate(DEFAULT_MPU_HZ);
	if(result != 0 )
		return 8;
	result = run_self_test();
	if(result != 0 )
		return 9;
	result = mpu_set_dmp_state(1);	//使艤DMP
	if(result != 0 )
		return 10;     
	return 0;
}


uint8_t MPU6050_bsp_read_id( AuroMPU6050 *mpu6050 ){
	uint8_t data;
	data = IIC_bsp_read( &mpu6050->iic , MPU6050Addr , MPU6050ID );
	return data;
}


void MPU6050_bsp_read_angle( AuroMPU6050 *mpu6050 ){
	_MPU6050_bsp_read_raw_data( mpu6050 );
	_MPU6050_bsp_data_filter( mpu6050 );
	_MPU6050_bsp_posture( mpu6050 );
}

void _MPU6050_bsp_read_raw_data( AuroMPU6050 *mpu6050 ){
	uint8_t datah,datal;
	datah = IIC_bsp_read( &mpu6050->iic , MPU6050Addr , ACCEL_XOUT_H);
	datal = IIC_bsp_read( &mpu6050->iic , MPU6050Addr , ACCEL_XOUT_L);
	mpu6050->data.accx = ((short int )((datah << 8 ) + datal)) / 8192.0;
	datah = IIC_bsp_read( &mpu6050->iic , MPU6050Addr , ACCEL_YOUT_H);
	datal = IIC_bsp_read( &mpu6050->iic , MPU6050Addr , ACCEL_YOUT_L);
	mpu6050->data.accy = ((short int )((datah << 8 ) + datal)) / 8192.0;
	datah = IIC_bsp_read( &mpu6050->iic , MPU6050Addr , ACCEL_ZOUT_H);
	datal = IIC_bsp_read( &mpu6050->iic , MPU6050Addr , ACCEL_ZOUT_L);
	mpu6050->data.accz = ((short int )((datah << 8 ) + datal)) / 8192.0;
	
	
	datah = IIC_bsp_read( &mpu6050->iic , MPU6050Addr , GYRO_XOUT_H);
	datal = IIC_bsp_read( &mpu6050->iic , MPU6050Addr , GYRO_XOUT_L);
	mpu6050->data.gyrox = ((short int )((datah << 8 ) + datal)) / 16.384;
	mpu6050->data.gyrox = mpu6050->data.gyrox - mpu6050->data.gyrox_offset;
	datah = IIC_bsp_read( &mpu6050->iic , MPU6050Addr , GYRO_YOUT_H);
	datal = IIC_bsp_read( &mpu6050->iic , MPU6050Addr , GYRO_YOUT_L);
	mpu6050->data.gyroy = ((short int )((datah << 8 ) + datal)) / 16.384;
	mpu6050->data.gyroy = mpu6050->data.gyroy - mpu6050->data.gyroy_offset;
	datah = IIC_bsp_read( &mpu6050->iic , MPU6050Addr , GYRO_ZOUT_H);
	datal = IIC_bsp_read( &mpu6050->iic , MPU6050Addr , GYRO_ZOUT_L);
	mpu6050->data.gyroz = ((short int )((datah << 8 ) + datal)) / 16.384;
	mpu6050->data.gyroz = mpu6050->data.gyroz - mpu6050->data.gyroz_offset;
	
	datah = IIC_bsp_read( &mpu6050->iic , MPU6050Addr , TEMP_H);
	datal = IIC_bsp_read( &mpu6050->iic , MPU6050Addr , TEMP_L);
	mpu6050->angle.temp = 36.53f + ((float)(((short int )((datah << 8 ) + datal))))/340.0f;
}


void _MPU6050_bsp_data_filter( AuroMPU6050 *mpu6050 ){

	mpu6050->data.accx = mpu6050->data.last_accx * 0.24  + mpu6050->data.accx * 0.76;
	mpu6050->data.accy = mpu6050->data.last_accy * 0.24  + mpu6050->data.accy * 0.76;
	mpu6050->data.accz = mpu6050->data.last_accz * 0.24  + mpu6050->data.accz * 0.76;
	
	mpu6050->data.gyrox = mpu6050->data.last_gyrox * 0.24 + mpu6050->data.gyrox * 0.76 ;
	mpu6050->data.gyroy = mpu6050->data.last_gyroy * 0.24 + mpu6050->data.gyroy * 0.76 ;
	mpu6050->data.gyroz = mpu6050->data.last_gyroz * 0.24 + mpu6050->data.gyroz * 0.76 ;
	
	mpu6050->data.last_accx = mpu6050->data.accx;
	mpu6050->data.last_accy = mpu6050->data.accy;
	mpu6050->data.last_accz = mpu6050->data.accz;
	
	mpu6050->data.last_gyrox = mpu6050->data.gyrox;
	mpu6050->data.last_gyroy = mpu6050->data.gyroy;
	mpu6050->data.last_gyroz = mpu6050->data.gyroz;
}

void _MPU6050_bsp_posture( AuroMPU6050 *mpu6050 ){
	float delta_yaw;
	mpu6050->angle.roll = atan2( mpu6050->data.accy , mpu6050->data.accz) * 57.29578;
	mpu6050->angle.pitch = -atan2( mpu6050->data.accx , mpu6050->data.accz) * 57.29578;
	

	
	mpu6050->angle.roll  = 0.7 * mpu6050->angle.roll + 0.1 * mpu6050->data.gyrox * mpu6050->dt;
	mpu6050->angle.pitch = 0.7 * mpu6050->angle.pitch + 0.1 * mpu6050->data.gyroy * mpu6050->dt;
	
	
	mpu6050->angle.roll = mpu6050->angle.roll - mpu6050->angle.roll_offset;
	mpu6050->angle.pitch = mpu6050->angle.pitch - mpu6050->angle.pitch_offset;
	
	mpu6050->angle.roll = (mpu6050->angle.last_roll*0.2 + mpu6050->angle.roll * 0.7);
	mpu6050->angle.pitch = (mpu6050->angle.last_pitch*0.2 + mpu6050->angle.pitch * 0.7);


	mpu6050->angle.last_roll = mpu6050->angle.roll;
	mpu6050->angle.last_pitch = mpu6050->angle.pitch;
	
	delta_yaw = mpu6050->data.gyroz * mpu6050->dt;
	if( fabsf(delta_yaw ) > 0.025 )
		mpu6050->angle.yaw   = mpu6050->angle.yaw + mpu6050->data.gyroz * mpu6050->dt;
}










void MPU6050_bsp_read_angle_dmp(AuroMPU6050 *mpu6050 ){

	float q0=1.0f,q1=0.0f,q2=0.0f,q3=0.0f;
	unsigned long sensor_timestamp;
	short gyro[3], accel[3], sensors;
	unsigned char more;
	long quat[4]; 
	if(dmp_read_fifo(gyro, accel, quat, &sensor_timestamp, &sensors,&more))return ;	 
	/* Gyro and accel data are written to the FIFO by the DMP in chip frame and hardware units.
	 * This behavior is convenient because it keeps the gyro and accel outputs of dmp_read_fifo and mpu_read_fifo consistent.
	**/
	/*if (sensors & INV_XYZ_GYRO )
	send_packet(PACKET_TYPE_GYRO, gyro);
	if (sensors & INV_XYZ_ACCEL)
	send_packet(PACKET_TYPE_ACCEL, accel); */
	/* Unlike gyro and accel, quaternions are written to the FIFO in the body frame, q30.
	 * The orientation is set by the scalar passed to dmp_set_orientation during initialization. 
	**/
	if(sensors&INV_WXYZ_QUAT) 
	{
		q0 = quat[0] / q30;	//q30俦式转刍为亍郑私
		q1 = quat[1] / q30;
		q2 = quat[2] / q30;
		q3 = quat[3] / q30; 
		//輪蹋謨战丞叶迖/邸诙迖/诮胁迖
		mpu6050->angle.pitch = asin(-2 * q1 * q3 + 2 * q0* q2)* 57.3;	// pitch
		mpu6050->angle.roll  = atan2(2 * q2 * q3 + 2 * q0 * q1, -2 * q1 * q1 - 2 * q2* q2 + 1)* 57.3;	// roll
		mpu6050->angle.yaw   = atan2(2*(q1*q2 + q0*q3),q0*q0+q1*q1-q2*q2-q3*q3) * 57.3;	//yaw
		mpu6050->angle.temp = 0;
	}else return ;
	return ;
}









