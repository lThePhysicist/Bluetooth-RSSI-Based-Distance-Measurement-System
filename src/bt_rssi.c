#include "bt_rssi.h"

// static buffers (no malloc on a 512-byte-RAM MCU)
#define RSSI_LENGTH 5
#define FTOA_BUFFER_SIZE 8

char RSSI_buffer[RSSI_LENGTH];  
char ftoa_buffer[FTOA_BUFFER_SIZE];  

void WD_OSCAL_AND_INITS(void)
{
  WDTCTL = WDTPW + WDTHOLD;
  LCD_Initialize();
  P1DIR |= GREENL + YELLOWL + REDL;
  P1OUT &= ~(GREENL + YELLOWL);
  P1OUT |= REDL;

  if (CALBC1_1MHZ == 0xFF)
  {
    while (1);
  }

  DCOCTL = 0;
  BCSCTL1 = CALBC1_1MHZ;
  DCOCTL = CALDCO_1MHZ;
  Uart_Init();
  __bis_SR_register(GIE);
}

void Uart_Init(void)
{
  P1SEL = BIT1 + BIT2;
  P1SEL2 = BIT1 + BIT2;
  UCA0CTL1 |= UCSSEL_2;
  UCA0BR0 = 26;                    // 1 MHz / 26 = 38400 baud (HC-05 AT-mode default)
  UCA0BR1 = 0;
  UCA0MCTL = UCBRF_0 + UCBRS_0;
  UCA0CTL1 &=~ UCSWRST;
  IE2 |= UCA0RXIE;
}

void uart_putc(const unsigned c)
{
  while (!(IFG2 & UCA0TXIFG));
  UCA0TXBUF = c;
}

void TX(const char *s)
{
  while (*s)
    uart_putc(*s++);
}

char *Get_RSSI(char *a, int index)
{
  // +INQ:1234:56:ABCDEF,1F00,FFC0  -> the RSSI field starts after the 2nd comma
  int k = index, commas = 0;
  while (k < RX_BUF_LEN - 1 && a[k] && commas < 2)
    if (a[k++] == ',') commas++;
  ft_strlcpy(RSSI_buffer, a + k, RSSI_LENGTH);
  return RSSI_buffer;
}

void Re_Arrange(char *a)
{
   __disable_interrupt();
   ft_memset(a, 0, RX_BUF_LEN);
   rx_idx = 0;
   __enable_interrupt();
}

char *Calculate_Dist(char *HexRssi)
{
  int current_db;
  float n;
  float distance;

  // RSSI is a 16-bit two's-complement hex value (FFC0 = -64 dBm)
  current_db = (int)(int16_t)(uint16_t)ft_hex2_dec(HexRssi);
  // Log-distance path loss: d = 10^((RSSI_1m - RSSI) / (10 n))  [m] -> cm
  n = (REF_RSSI_DBM - current_db) / (10.0f * PATH_LOSS_N);
  distance = 100.0f * powf(10.0f, n);
  if (distance > 999.0f) distance = 999.0f;   // 3 integer digits on the LCD
  Led_Control(distance);
  // NOTE: HexRssi points to a static buffer – the old free() here was undefined behaviour.

  return ft_ftoa(distance);
}

void Led_Control(float distance)
{
  P1OUT &= ~(GREENL + YELLOWL + REDL);
  if (distance < 100)       P1OUT |= REDL;      // < 1 m
  else if (distance < 200)  P1OUT |= YELLOWL;   // 1-2 m
  else                      P1OUT |= GREENL;    // > 2 m
}

// ---------------- libc replacements ----------------

int ft_strlen(const char *s)
{
  int i = 0;
  while (*(s + i))
    i++;
  return (i);
}

int ft_strnstr(const char *haystack, const char *needle, int len)
{
  unsigned int counter = 0;
  unsigned int len_needle = ft_strlen(needle);

  // returns the index of needle, or -1 if not found (0 is a valid index)
  if (len_needle == 0 || len == 0 || (unsigned)len < len_needle)
    return (-1);

  while (counter <= (len - len_needle) && haystack[counter] != '\0')
  {
    if (ft_strncmp(&haystack[counter], needle, len_needle) == 0)
      return (counter);
    counter++;
  }
  return (-1);
}

int ft_strncmp(const char *s1, const char *s2, int n)
{
  int i = 0;
  int dif = 0;

  if (n == 0)
    return (0);
  while ((s1[i] || s2[i]) && i < n)
  {
    dif = (unsigned char)s1[i] - (unsigned char)s2[i];
    if (dif != 0)
      break ;
    i++;
  }
  return (dif);
}

int ft_strlcpy(char *dst, char *src, int dstsize)
{
  int i = 0;
  int src_size = ft_strlen(src);

  if (dstsize)
  {
    while (src[i] && i < (dstsize - 1))
    {
      dst[i] = src[i];
      i++;
    }
    dst[i] = '\0';
  }
  return (src_size);
}

void *ft_memset(void *b, int c, int len)
{
  int i = 0;
  while (i < len)
  {
    ((unsigned char *)b)[i] = (unsigned char)c;
    i++;
  }
  return (b);
}

int ft_hex2_dec(const char *s)
{
  unsigned int num = 0;
  int i = -1;

  while (++i < 4 && *s)
  {
    char ch = *s++;
    if (ch >= '0' && ch <= '9')      num = num * 16 + (ch - '0');
    else if (ch >= 'A' && ch <= 'F') num = num * 16 + (ch - 'A' + 10);
    else if (ch >= 'a' && ch <= 'f') num = num * 16 + (ch - 'a' + 10);
  }
  return (num);
}

char *ft_ftoa(float Dist)
{
  int num = (int)Dist;
  int i = 0;

  num = (int)Dist;
  while(i<3)
  {
    ftoa_buffer[2-i] = num % 10 + 48;
    num /= 10;
    i++;
  }
  num = (int)(fmod(Dist, 1) * 1000);
  ftoa_buffer[3] = '.';
  i = 0;
  while(i < 3)
  {
    ftoa_buffer[6-i] = num % 10 + 48;
    num /= 10;
    i++;
  }
  ftoa_buffer[7] = 0;
  return (ftoa_buffer);
}
