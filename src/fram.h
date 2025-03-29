// Header file for SPI FRAM: AJW 10/12/15
// Version 1.1

#define FR_FSTRD 0x0B           // Fast Read
#define SLEEP 0xB9              // Enter sleep mode
#define RDID   0x9F             // Read device ID
#define FR_RDSR 0x05		// Instruction 5 is Read Status Register
#define FR_READ 0x03		// Instruction 3 is Read 
#define FR_WRITE 0x02		// Instruction 2 is Write
#define FR_WRDI 0x04		// Instruction 4 is Write disable
#define FR_WREN 0x06		// Instruction 6 is Write enable
#define FR_WRSR 0x01		// Instruction 1 is Write Status Register
#define DUMMY   0x00            // Dummy byte

#define MAXMEM 0x3fff0     // 256Kx8 FRAM ==> 0-0x3ffff

                                            // reserve a 16 byte block for parameter storage
// constants
enum FR_states {FR_ENABLE,FR_DISABLE};

// prototypes

  
void write_record(void );
void upload (void );

