#include <msp430.h>
#include "lcd.h"

void delayMs(unsigned int ms)
{
    while (ms--)
    {
        __delay_cycles(1000);  // 1ms @ 1MHz
    }
}

void pulseEnable(void)
{
    LCD_CTRL_PORT |= EN;
    delayMs(1);
    LCD_CTRL_PORT &= ~EN;
    delayMs(1);
}

void sendNibble(unsigned char nibble)
{
    LCD_DATA_PORT &= ~(D4 | D5 | D6 | D7); // clear first
    if (nibble & 0x01) LCD_DATA_PORT |= D4;
    if (nibble & 0x02) LCD_DATA_PORT |= D5;
    if (nibble & 0x04) LCD_DATA_PORT |= D6;
    if (nibble & 0x08) LCD_DATA_PORT |= D7;
    pulseEnable();
}

void LCD_Command(unsigned char cmd)
{
    LCD_CTRL_PORT &= ~RS;              // RS = 0: command
    sendNibble((cmd >> 4) & 0x0F);      // high nibble
    sendNibble(cmd & 0x0F);             // low nibble
    delayMs(2);
}

void LCD_Char(unsigned char data)
{
    LCD_CTRL_PORT |= RS;               // RS = 1: data
    sendNibble((data >> 4) & 0x0F);     // high nibble
    sendNibble(data & 0x0F);           // low nibble
    delayMs(2);
}

void LCD_String(char *str)
{
    while (*str) {
        LCD_Char(*str++);
    }
}

void LCD_Set_Cursor(unsigned char row, unsigned char col)
{
    // row: 1..2, col: 1..16 (1-based). 'address' used to be uninitialised for row 0.
    unsigned char address;
    if (col < 1) col = 1;
    if (col > 16) col = 16;
    address = (row == 2) ? (0xC0 + (col - 1)) : (0x80 + (col - 1));

    LCD_Command(address);
}

void LCD_Clear(void)
{
    LCD_Command(0x01);
    delayMs(2);
}

void LCD_Initialize(void)
{
    LCD_DATA_DIR |= D4 | D5 | D6 | D7;
    LCD_CTRL_DIR |= RS | EN;

    LCD_CTRL_PORT &= ~(RS | EN);
    delayMs(20);

    // init sequence (4-bit mode)
    sendNibble(0x03); delayMs(5);
    sendNibble(0x03); delayMs(5);
    sendNibble(0x03); delayMs(5);
    sendNibble(0x02); delayMs(1);

    LCD_Command(0x28);  // 4-bit, 2 lines, 5x8 font
    LCD_Command(0x0C);  // display on, cursor off
    LCD_Command(0x06);  // Cursor move right
    LCD_Command(0x01);  // Clear display
    delayMs(2);
}
