// AJW: 26/05/22
// updated 1/3/25 to test yamx2_V1.5 for encoder storage only
// Usage: initialise the data record
#include "definitions.h"
#include  "fram.h"
#include "global.h"

// local functions declared 
  static void print_record(void);
  static void init_record(void);
  static void FR_write_enable(void);
  static void FR_write_disable(void);
  static void FR_command(uint32_t addr18, uint8_t cmd);
  static void FR_block_write( uint32_t addr18,
                    uint8_t * buffer,
                    uint8_t size);
   static void FR_block_read ( uint32_t addr18,
                    uint8_t * buffer,
                    uint8_t size);
   
/****************************************************************************/
// This structure is written to FRAM and
// stores the retrieved record prior to printing to UART
struct {
        uint32_t  left_pulse_count, right_pulse_count;
} dataq;
/****************************************************************************/
// this must match the structure contents
  static void init_record(void)
{
  //  dataq.left_pulse_count = left.pulse_count;
  //  dataq.right_pulse_count = right.pulse_count;
    dataq.left_pulse_count = POS1CNT;
    dataq.right_pulse_count = POS2CNT;
}
  
/****************************************************************************/
// The 'print...' functions are used by upload() to print to terminal  
  
 static void print_header(void)
{
    printf("lpos rpos\r\n");
}
/****************************************************************************/
/* This function must be modified to match the record being transmitted.
 * typically printf() does not support uintx_t types so have to cast to the
 * more traditional types .... */
  static void print_record(void)
{
    printf("%ld %ld\r\n", 
            (long) dataq.left_pulse_count, 
            (long) dataq.right_pulse_count);
}
/****************************************************************************/
/* Enable FRAM write mode */
  static void FR_write_enable(void)
{
    uint8_t tx;
    tx = FR_WREN;                   // Enable opcode
    FRAM_CS_Clear();                // Enable fram
    SPI2_Write(&tx,1);              // Sends WREN opcode
    while (SPI2_IsTransmitterBusy());          // wait for transfer complete
    FRAM_CS_Set();                  // Disable fram
}
/****************************************************************************/
/* Disable FRAM write mode */
  static void FR_write_disable(void)
{
    uint8_t tx;
    tx = FR_WRDI;                   // Disable opcode
    FRAM_CS_Clear();                // Enable fram
    SPI2_Write(&tx,1);              // Sends WRDI opcode
    while (SPI2_IsTransmitterBusy());          // wait for transfer complete
    FRAM_CS_Set();                  // Disable fram
}
/****************************************************************************/

  static  void FR_command(uint32_t addr18, uint8_t cmd)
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
  static void FR_block_write( uint32_t addr18,
                    uint8_t * buffer,
                    uint8_t size)
/* Write n bytes from buffer to SPI FRAM/FRAM */
{
    FR_write_enable();          // Set WREN
    FRAM_CS_Clear();            // re-enable fram            
 	FR_command(addr18, FR_WRITE); // Write byte opcode
    SPI2_Write(buffer,size);     // write block  
    while (SPI2_IsTransmitterBusy());          // wait for transfer complete
    FRAM_CS_Set();                // Disable device
}
/*****************************************************************************/
/* Read up to 'size' bytes from FRAM */
  static void FR_block_read ( uint32_t addr18,
                    uint8_t * buffer,
                    uint8_t size)
/* Read n bytes from SPI FRAM/FRAM to buffer */
{
    FRAM_CS_Clear();		// enable device
    FR_command(addr18, FR_READ);	// send read command opcode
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
    FR_block_write(mem_ptr,(uint8_t *) &dataq, size);
    mem_ptr += size;
    record_num ++;
     // now write the count to the reserved block in FRAM
    FR_block_write( MAXMEM, (uint8_t *) &record_num, 2);
    if ((mem_ptr + size) > MAXMEM) {   // FRAM1 full so stop!
        mem_ptr = 0;
        FR_write_disable();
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
    FR_block_read( MAXMEM,(uint8_t *) &record_num, 2);
    printf("\r\nRecords: %d\r\n",record_num);
    print_header();
    for (i=0; i<record_num; i++) {
        // read the record structure
        FR_block_read(mem_ptr,(uint8_t *) &dataq, size);
        print_record();
        // increment pointer to start of next record
        mem_ptr += size;
    }
}
/*****************************************************************************/