#ifndef BT_RSSI_H
#define BT_RSSI_H

#include <msp430.h>
#include <stdint.h>
#include "intrinsics.h"
#include "stdlib.h"
#include "math.h"
#include "lcd.h"   /* lower-case: the file is lcd.h (case-sensitive file systems) */
#include <string.h>

// ---------------- user configuration ----------------
// MAC of the device to track, exactly as the HC-05 prints it in +INQ (e.g. "1234:56:ABCDEF")
#define TARGET_MAC   "1234:56:ABCDEF"
#define RX_BUF_LEN   80
#define REF_RSSI_DBM (-55)   // measured RSSI at 1 m (calibrate!)
#define PATH_LOSS_N  1.8f    // path-loss exponent (1.6-1.8 indoor LOS, 2 free space, 3-4 obstructed)

// LEDs – all on port 1. (The red LED used to be on P2.0, which is also the LCD RS line.)
#define GREENL  BIT0         // P1.0
#define YELLOWL BIT3         // P1.3
#define REDL    BIT6         // P1.6

// init
void    WD_OSCAL_AND_INITS(void);
void    Uart_Init(void);
void    Re_Arrange(char *a);
void    Led_Control(float distance);

// UART
void    TX(const char *s);
void    uart_putc(const unsigned c);

// RSSI -> distance
char    *Get_RSSI(char *a, int index);
char    *Calculate_Dist(char *HexRssi);

// small libc replacements (libft style)
int     ft_strnstr(const char *haystack, const char *needle, int len);
int     ft_strlen(const char *s);
int     ft_strncmp(const char *s1, const char *s2, int n);
int     ft_strlcpy(char *dst, char *src, int dstsize);
void    *ft_memset(void *b, int c, int len);
int     ft_hex2_dec(const char *s);
char    *ft_ftoa(float Dist);

extern volatile unsigned int rx_idx;

#endif
