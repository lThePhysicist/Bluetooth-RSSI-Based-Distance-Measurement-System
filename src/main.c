/*
 * Bluetooth RSSI based distance meter – MSP430G2553 + HC-05 (master) + 16x2 LCD
 * Author: Mert Konyar
 *
 * Loop:  AT+INQ  -> HC-05 lists nearby devices as  +INQ:<MAC>,<class>,<RSSI hex>
 *        find TARGET_MAC in the RX buffer -> take its RSSI -> log-distance path loss
 *        -> distance on the LCD + traffic-light LEDs (red < 1 m, yellow < 2 m, green >= 2 m)
 */
#include "bt_rssi.h"

volatile unsigned int rx_idx = 0;           /* written by the ISR -> volatile */
char BUFF[RX_BUF_LEN] = {0};

int main(void)
{
    int   pos;
    char *hexRssi;
    char *distStr;

    WD_OSCAL_AND_INITS();

    while (1)
    {
        /* Inquire until the target MAC shows up in the buffer */
        while ((pos = ft_strnstr(BUFF, TARGET_MAC, RX_BUF_LEN)) < 0)
        {
            Re_Arrange(BUFF);
            TX("AT+INQ\r\n");
            __delay_cycles(1500000);            /* ~1.5 s inquiry window @ 1 MHz */
            TX("AT+INQC\r\n");                  /* cancel inquiry */
        }

        LCD_Clear();
        LCD_Set_Cursor(1, 1);
        LCD_String("Distance:");
        LCD_Set_Cursor(2, 6);

        hexRssi = Get_RSSI(BUFF, pos);
        distStr = Calculate_Dist(hexRssi);
        LCD_String(distStr);
        LCD_String(" cm");

        Re_Arrange(BUFF);
    }
}

/* USCI_A0 RX interrupt: append every received byte, never write past the buffer */
#pragma vector = USCIAB0RX_VECTOR
__interrupt void RX_ISR(void)
{
    char c = UCA0RXBUF;
    if (rx_idx < RX_BUF_LEN - 1)
        BUFF[rx_idx++] = c;                 /* last byte stays '\0' */
}
