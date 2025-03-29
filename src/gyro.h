// MPU6050 base address (can be switched to 0x69 using ADO input)
#define MPU6050     0x68 
// MPU6050 internal registers
#define PWR_MGMT_1  0x6B    // bit 6 = SLEEP
#define GYRO_CONFIG 0x1B
#define GYRO_XOUT_H 0x43    //as the module is mounted vertically, this is 'Z' 
#define GYRO_XOUT_L 0x44    //as the module is mounted vertically, this is 'Z'
#define GYRO_YOUT_H 0x45  
#define GYRO_YOUT_L 0x46
#define GYRO_ZOUT_H 0x47  
#define GYRO_ZOUT_L 0x48
#define USER_CTRL   0x6A
#define WHOAMI      0x75
// Register values
#define GYRO_CFG_VAL   0x18 // GYRO_CONFIG[4:3] = FS select
                            // 0=+/-250, 1=+/-500, 2=+/-1000, 3=+/-2000
#define WAKE_UP     0x00
#define I2C_RESET   0x02

// Function prototypes
void I2C2_register_write (uint8_t, uint8_t);
uint8_t I2C2_register_read (uint8_t);
uint16_t gyroX_read (void);
uint16_t gyroY_read (void);
uint16_t gyroZ_read (void);
void gyroX_read_and_output (void);
void gyroY_read_and_output (void);
void gyroZ_read_and_output (void);
void whoami (void);
void gyro_init(void);

