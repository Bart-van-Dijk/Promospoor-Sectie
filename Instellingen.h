// Instellingen

#define MUN_INPUTS 9
#define NUM_OUTPUTS 4

// EEPROM address
#define ADDR_ID 0
#define ADDR_TYPE 1

// CAN berichten 
#define CAN_MASTER_ID 0
#define CAN_MY_BASE_ID 1

#define BERICHT_SOORT_STATUS 1
#define BERICHT_SOORT_SENSOR 2
#define BERICHT_SOORT_OUTPUT 3

/*
CAN BUS structuur

packet id = target

0 = source
1 = soort
2 = id
3 = waarde
*/

// Pinnen NANO versie 1 ----------------------------------------------------

// #define	PIN_RX 0	// niet gebruiken, voor serial monitor
// #define PIN_TX 1	//  niet gebruiken, voor serial monitor
// #define	PIN_CAN_INT 2	// CAN INT pin
// #define RELAIS_1 3	// PWM
// #define	RELAIS_2 4	
// #define	RELAIS_3 5 // PWM
// #define	RELAIS_4 6	// PWM

// #define SENSOR_8 7 // Staat als connectie D10 op bord versie 1
// #define	SENSOR_6 8
// #define	SENSOR_7 9	// PWM 

// #define PIN_CAN_CS 10	// SPI SS - CAN CS
// #define PIN_CAN_SI 11	// SPI MOSI - CAN SI
// #define PIN_CAN_SO 12	// SPI MISO - CAN SO
// #define	PIN_CAN_SCK 13 // SPI SCK - CAN SCK

// #define	SENSOR_0 A0 // D14
// #define	SENSOR_1 A1 // D15
// #define SENSOR_2 A2 // D16
// #define	SENSOR_3 A3 // D17
// #define PIN_SDA	A4 
// #define PIN_SCL	A5 
// #define SENSOR_4 A6  // alleen analoog
// #define	SENSOR_5 A7  // alleen analoog


// Pinnen NANO versie 2 ----------------------------------------------------

// #define PIN_RX 0	// niet gebruiken, voor serial monitor
// #define PIN_TX 1	//  niet gebruiken, voor serial monitor
// #define PIN_CAN_INT 2	// CAN INT pin
// #define RELAIS_0 3	// PWM
// #define RELAIS_1 4	
// #define RELAIS_2 5 // PWM
// #define RELAIS_3 6	// PWM

#define STATUS_LED 7
// #define SENSOR_6 8
// #define SENSOR_7 9	// PWM 

// #define PIN_CAN_CS 10	// SPI SS - CAN CS
// #define PIN_CAN_SI 11	// SPI MOSI - CAN SI
// #define PIN_CAN_SO 12	// SPI MISO - CAN SO
// #define PIN_CAN_SCK 13 // SPI SCK - CAN SCK

// #define SENSOR_0 A0 // D14
// #define SENSOR_1 A1 // D15
// #define SENSOR_2 A2 // D16
// #define SENSOR_3 A3 // D17
// #define SENSOR_4	A4 of I2C 
// #define SENSOR_5	A5 of I2C 
// #define A6  // alleen analoog, niet connected
// #define A7  // alleen analoog, niet connected

