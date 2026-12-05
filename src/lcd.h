#ifndef LCD_H_
#define LCD_H_

// MSP430 port mapping
#define LCD_DATA_PORT    P2OUT
#define LCD_DATA_DIR     P2DIR

#define LCD_CTRL_PORT    P2OUT
#define LCD_CTRL_DIR     P2DIR

#define RS BIT0  // P2.0
#define EN BIT1  // P2.1

#define D4 BIT2  // P2.2
#define D5 BIT3  // P2.3
#define D6 BIT4  // P2.4
#define D7 BIT5  // P2.5

// prototypes
void LCD_Initialize(void);
void LCD_Command(unsigned char);
void LCD_Char(unsigned char);
void LCD_String(char *);
void LCD_Clear(void);
void LCD_Set_Cursor(unsigned char, unsigned char);

#endif /* LCD_H_ */
