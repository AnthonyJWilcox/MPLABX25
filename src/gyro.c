// Gyro functions
// AJW 24/04/22
// *****************************************************************************
#include "definitions.h"
#include "gyro.h"
// *****************************************************************************
// MPU6050 register write
void I2C2_register_write (uint8_t addr, uint8_t val)
{
    uint8_t tx[2];
    tx[0]=addr;
    tx[1]=val;  
    I2C2_Write(MPU6050,tx,2);
    while (I2C2_IsBusy());
}
// *****************************************************************************
// Reading internal registers requires a WriteRead() operation)
uint8_t I2C2_register_read (uint8_t addr)
{
    uint8_t rxbyte;
    I2C2_WriteRead(MPU6050,&addr,1,&rxbyte,1);  // read register value
    while (I2C2_IsBusy());
    return rxbyte;
}
// *****************************************************************************
void gyro_init(void)
{
    I2C2_register_write(USER_CTRL, I2C_RESET);
    I2C2_register_write(GYRO_CONFIG, GYRO_CFG_VAL);
    I2C2_register_write(PWR_MGMT_1, WAKE_UP);
}
// *****************************************************************************
void whoami (void)
{
    printf("\r\nGyro test\r\n");
    gyro_init();
    printf("\r\n*whoami = %02X\r\n", I2C2_register_read(WHOAMI));
}
// *****************************************************************************

void gyroX_read_and_output (void)
{
    uint16_t hi,lo;
    int16_t val, sum = 0;
    do {
        hi = I2C2_register_read(GYRO_XOUT_H);
        lo = I2C2_register_read(GYRO_XOUT_L);
        val = ((int16_t) hi*256 + lo);
        sum = sum + val;
        printf("\r\nhi=%3d lo=%3d gyroX=%6d sum=%6d",hi,lo,val,sum);
        CORETIMER_DelayMs(200);
    } while (!BUTTON_LEFT_Get());
}
// *****************************************************************************
uint16_t gyroX_read (void)
{
    uint16_t hi,lo;
    hi = I2C2_register_read(GYRO_XOUT_H);
    lo = I2C2_register_read(GYRO_XOUT_L);   
    return (hi*256 + lo);
}
// *****************************************************************************
void gyroY_read_and_output (void)
{
    uint16_t hi,lo;
    int16_t val, sum = 0;
    do {
        hi = I2C2_register_read(GYRO_YOUT_H);
        lo = I2C2_register_read(GYRO_YOUT_L);
        val = ((int16_t) hi*256 + lo);
        sum = sum + val;
        printf("\r\nhi=%3d lo=%3d gyroY=%6d sum=%6d",hi,lo,val,sum);
        CORETIMER_DelayMs(200);
    } while (!BUTTON_LEFT_Get());
}
// *****************************************************************************
uint16_t gyroY_read (void)
{
    uint16_t hi,lo;
    hi = I2C2_register_read(GYRO_YOUT_H);
    lo = I2C2_register_read(GYRO_YOUT_L);   
    return (hi*256 + lo);
}
// *****************************************************************************
void gyroZ_read_and_output (void)
{
    uint16_t hi,lo;
    int16_t val, sum = 0;
    do {
        hi = I2C2_register_read(GYRO_ZOUT_H);
        lo = I2C2_register_read(GYRO_ZOUT_L);
        val = ((int16_t) hi*256 + lo);
        sum = sum + val;
        printf("\r\nhi=%3d lo=%3d gyroZ=%6d sum=%6d",hi,lo,val,sum);
        CORETIMER_DelayMs(200);
    } while (!BUTTON_LEFT_Get());
}
// *****************************************************************************
uint16_t gyroZ_read (void)
{
    uint16_t hi,lo;
    hi = I2C2_register_read(GYRO_ZOUT_H);
    lo = I2C2_register_read(GYRO_ZOUT_L);   
    return (hi*256 + lo);
}
// *****************************************************************************
