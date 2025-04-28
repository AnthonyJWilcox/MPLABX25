// Header file for SPI FRAM: AJW 10/12/15
// Version 1.1

#define fram_FSTRD 0x0B           // Fast Read
#define fram_SLEEP 0xB9              // Enter sleep mode
#define fram_RDID   0x9F             // Read device ID
#define fram_RDSR 0x05		// Instruction 5 is Read Status Register
#define fram_READ 0x03		// Instruction 3 is Read 
#define fram_WRITE 0x02		// Instruction 2 is Write
#define fram_WRDI 0x04		// Instruction 4 is Write disable
#define fram_WREN 0x06		// Instruction 6 is Write enable
#define fram_WRSR 0x01		// Instruction 1 is Write Status Register
#define fram_DUMMY   0x00            // Dummy byte
// reserve a 16 byte block for parameter storage
#define MAXMEM 0x3fff0     // 256Kx8 FRAM ==> 0-0x3ffff

// prototypes
void write_record(void );
void upload (void );
