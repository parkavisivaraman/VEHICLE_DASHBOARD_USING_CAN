#ifndef HEADER_H
#define HEADER_H

#include <LPC21xx.h>

#define SW1 (1<<14)
#define SW2 (1<<15)
#define SW3 (1<<16)

#define BUZ (1<<17)

#define LCD_d (0xFF)
#define RS    (1<<8)
#define E    (1<<9)

#define L1 (1<<17)
#define L2 (1<<18)
#define L3 (1<<19)

#define R1 (1<<20)
#define R2 (1<<21)
#define R3 (1<<22)

#define LEFT_LEDS  (L1|L2|L3)
#define RIGHT_LEDS (R1|R2|R3)

typedef struct
{
    unsigned int id;
    unsigned int rtr;
    unsigned int dlc;
    unsigned int byteA;
    unsigned int byteB;
} CAN2_MSG;

/* Delay functions */
void delay_milliseconds(unsigned int);
void delay_seconds(unsigned int);

/* CAN functions */
void can2_init(void);
void can2_tx(CAN2_MSG);
void can2_rx(CAN2_MSG *);

/* UART functions */
void uart0_init(void);
void uart0_tx_char(unsigned char);
void uart0_tx_string(unsigned char *);
void uart0_tx_hex(unsigned int);

/* LCD functions */
void LCD_INIT(void);
void LCD_COMMAND(unsigned char);
void LCD_DATA(unsigned char);
void LCD_STRING(unsigned char *);
void CGRAM_WRITE(void);

#endif