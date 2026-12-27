#include "header.h"
unsigned char right_arrow[8] =
{0x04,0x02,0x1F,0x02,0x04,0x00,0x00,0x00};

unsigned char left_arrow[8] =
{0x04,0x08,0x1F,0x08,0x04,0x00,0x00,0x00};
void LCD_COMMAND(unsigned char cmd)
{
    IOCLR0=LCD_d;
    IOSET0=cmd;
    IOCLR0=RS;
    IOSET0=E;
    delay_milliseconds(2);
    IOCLR0=E;
}
void LCD_DATA(unsigned char data)
{
    IOCLR0=LCD_d;
    IOSET0=data;
    IOSET0=RS;
    IOSET0=E;
    delay_milliseconds(2);
    IOCLR0=E;
}
void LCD_INIT(void)
{
    IODIR0|=LCD_d | RS | E;
    LCD_COMMAND(0X01);
    LCD_COMMAND(0x02);
    LCD_COMMAND(0x0c);
    LCD_COMMAND(0x38);
}
void LCD_STRING(unsigned char *str)
{
    unsigned char pos=0;
    while(*str){
        LCD_DATA(*str++);
        pos++;
        if(pos==16)
            LCD_COMMAND(0xc0);
    }
}
void LCD_INTEGER(int n)
{
    signed char i=0;
    unsigned char arr[5];
    if(n==0)
        LCD_DATA('0');
    else{
        if(n<0){
            LCD_DATA('_');
            n=-n;
        }
        while(n>0){
           arr[i++]=n%10;
           n=n/10;
        }
        for(i=i-1;i>=0;i--)
            LCD_DATA(arr[i]+48);
    }
}
void CGRAM_WRITE(void)
{
unsigned char i;
LCD_COMMAND(0x40);
for(i=0;i<8;i++)
{
LCD_DATA(left_arrow[i]);
}
LCD_COMMAND(0x48);
for(i=0;i<8;i++)
{
LCD_DATA(right_arrow[i]);
}
}
