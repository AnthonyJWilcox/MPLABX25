// AJW: 27/03/25
//
// Usage: initialise the data record
#include "definitions.h"
#include  "fram.h"
#include "global.h"
#include "units.h"

// local functions declared 
  static void print_record(void);
  static void init_record(void);
  static void fram_write_enable(void);
  static void fram_write_disable(void);
  static void fram_command(uint32_t addr18, uint8_t cmd);
  static void fram_block_write( uint32_t addr18,
                    uint8_t * buffer,
                    uint8_t size);
   static void fram_block_read ( uint32_t addr18,
                    uint8_t * buffer,
                    uint8_t size);
   
#define PROFILE
   
/****************************************************************************/
// This structure is written to FRAM and
// stores the retrieved record prior to printing to UART
#ifdef STEERING 
   
   struct {
        float d2go;
        uint16_t  L60;
        uint16_t  R60;
        uint16_t  L0;
        uint16_t  R0;
        float steering;
        int16_t error;
} dataq;
/****************************************************************************/
// this must match the structure contents
  static void init_record(void)
{
    dataq.d2go = prf.d2go;
    dataq.L60 = sensor_current[L60];
    dataq.R60 = sensor_current[R60];
    dataq.L0 = sensor_current[L0];
    dataq.R0 = sensor_current[R0];
    dataq.error = steering.en0;
    dataq.steering = steering.correction;
}
  
/****************************************************************************/
// The 'print...' functions are used by upload() to print to terminal  
  
 static void print_header(void)
{
    printf("D2GO  L60  L0    R0   R60 Correction Error\r\n");
}
/****************************************************************************/
/* This function must be modified to match the record being transmitted.
 * typically printf() does not support uintx_t types so have to cast to the
 * more traditional types .... */
  static void print_record(void)
{
    printf("%f %d %d %d %d %f %d\r\n", pulses_to_m(dataq.d2go), dataq.L60,dataq.L0,
            dataq.R0,dataq.R60, dataq.steering , dataq.error);
}
  
#endif
/****************************************************************************/
  #ifdef PROFILE 
   
   struct {
        float set_speed;
        float fwd_position;
        float rot_position;
        float ff,pd;         
} dataq;
/****************************************************************************/
// this must match the structure contents
  static void init_record(void)
{
    dataq.set_speed = prf.current_speed * NDELTA_T;
    dataq.fwd_position = fwd.measured_position;
    dataq.rot_position  = rot.measured_position;
    dataq.ff = fwd.ff;
    dataq.pd = fwd.pd;
}
  
/****************************************************************************/
// The 'print...' functions are used by upload() to print to terminal  
  
 static void print_header(void)
{
     printf("set_speed fwd_position rot_position fwdff  fwdpd\r\n");
}
/****************************************************************************/
/* This function must be modified to match the record being transmitted.
 * typically printf() does not support uintx_t types so have to cast to the
 * more traditional types .... */
  static void print_record(void)
{
      printf("%d %d %d %d %d\r\n", 
              (int32_t)dataq.set_speed, 
              (int32_t)dataq.fwd_position, 
              (int32_t)dataq.rot_position,
              (int32_t) dataq.ff, 
              (int32_t) dataq.pd);
}
  
#endif
/****************************************************************************/
  #ifdef SPEEDTEST 
   
   struct {
        int32_t leftpos;
        int32_t rightpos;       
} dataq;
/****************************************************************************/
// this must match the structure contents
  static void init_record(void)
{
    dataq.leftpos = POS2CNT;
    dataq.rightpos = POS1CNT;
}
  
/****************************************************************************/
// The 'print...' functions are used by upload() to print to terminal  
  
 static void print_header(void)
{
     printf("leftpos rightpos\r\n");
}
/****************************************************************************/
/* This function must be modified to match the record being transmitted.
 * typically printf() does not support uintx_t types so have to cast to the
 * more traditional types .... */
  static void print_record(void)
{
      printf("%d %d \r\n", dataq.leftpos,dataq.rightpos);
}
  
#endif
/****************************************************************************/
 #ifdef DUTY 
   
   struct {
        float set_speed;
        float fwd_position;
        float rot_position; 
        int16_t left_duty;
        int16_t right_duty;
} dataq;
/****************************************************************************/
// this must match the structure contents
  static void init_record(void)
{
    dataq.set_speed = prf.current_speed;
    dataq.fwd_position = fwd.current_position;
    dataq.rot_position  = rot.current_position;
    dataq.left_duty = left.duty;
    dataq.right_duty = right.duty;
}
  
/****************************************************************************/
// The 'print...' functions are used by upload() to print to terminal  
  
 static void print_header(void)
{
     printf("set_speed fwd_position rot_position left_duty right_duty\r\n");
}
/****************************************************************************/
/* This function must be modified to match the record being transmitted.
 * typically printf() does not support uintx_t types so have to cast to the
 * more traditional types .... */
  static void print_record(void)
{
      printf("%d %d %d %d %d\r\n", (int32_t)dataq.set_speed, 
              (int32_t)dataq.fwd_position, 
              (int32_t)dataq.rot_position,
              dataq.left_duty, dataq.right_duty);
}
  
#endif
/****************************************************************************/  
/* Enable FRAM write mode */
  static void fram_write_enable(void)
{
    uint8_t tx;
    tx = fram_WREN;                   // Enable opcode
    FRAM_CS_Clear();                // Enable fram
    SPI2_Write(&tx,1);              // Sends WREN opcode
    while (SPI2_IsTransmitterBusy());          // wait for transfer complete
    FRAM_CS_Set();                  // Disable fram
}
/****************************************************************************/
/* Disable FRAM write mode */
  static void fram_write_disable(void)
{
    uint8_t tx;
    tx = fram_WRDI;                   // Disable opcode
    FRAM_CS_Clear();                // Enable fram
    SPI2_Write(&tx,1);              // Sends WRDI opcode
    while (SPI2_IsTransmitterBusy());          // wait for transfer complete
    FRAM_CS_Set();                  // Disable fram
}
/****************************************************************************/

  static  void fram_command(uint32_t addr18, uint8_t cmd)
{
    uint8_t hi,mid,lo;
    uint8_t tx[4];
    
    hi = (uint8_t) (addr18>>16);
    mid = (uint8_t) (addr18 >>8);
    lo = (uint8_t) (addr18);
    tx[0] = cmd;    // write command
    tx[1] = hi;     // hi byte of address
    tx[2] = mid;    // mid byte of address
    tx[3] = lo;     // lo byte of address
    SPI2_Write(tx,4);
    while (SPI2_IsTransmitterBusy());          // wait for transfer complete
}
/*****************************************************************************/
/* Write up to 'size' bytes to FRAM */
  static void fram_block_write( uint32_t addr18,
                    uint8_t * buffer,
                    uint8_t size)
/* Write n bytes from buffer to SPI FRAM/FRAM */
{
    fram_write_enable();          // Set WREN
    FRAM_CS_Clear();            // re-enable fram            
 	fram_command(addr18, fram_WRITE); // Write byte opcode
    SPI2_Write(buffer,size);     // write block  
    while (SPI2_IsTransmitterBusy());          // wait for transfer complete
    FRAM_CS_Set();                // Disable device
}
/*****************************************************************************/
/* Read up to 'size' bytes from FRAM */
  static void fram_block_read ( uint32_t addr18,
                    uint8_t * buffer,
                    uint8_t size)
/* Read n bytes from SPI FRAM/FRAM to buffer */
{
    FRAM_CS_Clear();		// enable device
    fram_command(addr18, fram_READ);	// send read command opcode
    while (SPI2_IsTransmitterBusy());   // wait for transfer complete
    SPI2_Read(buffer, size);           // 
    FRAM_CS_Set();             // Disable device
}
/*****************************************************************************/
/* write record  */
 void write_record (void)
{
   static uint32_t mem_ptr = 0;
   static uint16_t record_num = 0;
   uint8_t size;
  
    size = sizeof(dataq);
    init_record();
    fram_block_write(mem_ptr,(uint8_t *) &dataq, size);
    mem_ptr += size;
    record_num ++;
     // now write the count to the reserved block in FRAM
    fram_block_write( MAXMEM, (uint8_t *) &record_num, 2);
    if ((mem_ptr + size) > MAXMEM) {   // FRAM1 full so stop!
        mem_ptr = 0;
        fram_write_disable();
    }
}
            
/*****************************************************************************/
/*upload data from SPI memory through the data structure to PC. */
void upload(void)
{
    uint32_t mem_ptr = 0;
    uint16_t record_num = 0;
    uint16_t i;
    uint8_t size;
    size = sizeof(dataq);
    
// read number of records from reserved memory area (top 16 bytes)
    fram_block_read( MAXMEM,(uint8_t *) &record_num, 2);
    printf("\r\nRecords: %d\r\n",record_num);
    print_header();
    for (i=0; i<record_num; i++) {
        // read the record structure
        fram_block_read(mem_ptr,(uint8_t *) &dataq, size);
        print_record();
        // increment pointer to start of next record
        mem_ptr += size;
    }
}
/*****************************************************************************/