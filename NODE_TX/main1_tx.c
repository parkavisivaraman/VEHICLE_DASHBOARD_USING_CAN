#include "header.h"

int main(void)
{
    unsigned char wiper=0;
    unsigned char left=0;
    unsigned char right=0;
    unsigned char status;

    CAN2_MSG m1;

    IODIR0 |= BUZ;

    LCD_INIT();
    CGRAM_WRITE();

    
    LCD_COMMAND(0x80);
    LCD_STRING("CAR DASHBOARD");
    LCD_COMMAND(0xC0);
    LCD_STRING("USING CAN");

    delay_seconds(2);
	can2_init();


    while(1)
    {
        if((IOPIN0 & SW1)==0)
        {
            delay_milliseconds(30);

            if((IOPIN0 & SW1)==0)
            {
                wiper = !wiper;

                while((IOPIN0 & SW1)==0);

                delay_milliseconds(30);
            }
        }

        if((IOPIN0 & SW2)==0)
        {
            delay_milliseconds(30);

            if((IOPIN0 & SW2)==0)
            {
                left = !left;

                while((IOPIN0 & SW2)==0);

                delay_milliseconds(30);
            }
        }

        if((IOPIN0 & SW3)==0)
        {
            delay_milliseconds(30);

            if((IOPIN0 & SW3)==0)
            {
                right = !right;

                while((IOPIN0 & SW3)==0);

                delay_milliseconds(30);
            }
        }

        status = 0;

        if(wiper)
            status |= 1;

        if(left)
            status |= 2;

        if(right)
            status |= 4;

        m1.id = 0x100;
        m1.rtr = 0;
        m1.dlc = 1;
        m1.byteA = status;
        m1.byteB = 0;

        can2_tx(m1);

         /* LCD ROW 1 */
        LCD_COMMAND(0x80);
        LCD_STRING("CAR DASHBOARD   ");

        /* LCD ROW 2 */
        LCD_COMMAND(0xC0);

        if(wiper)
            LCD_STRING("WIPER: ON 180DEG");
        else
            LCD_STRING("WIPER: OFF 0DEG ");

        /* LCD ROW 3 */
        LCD_COMMAND(0x94);

        if(left)
        {
            LCD_DATA(0);
            LCD_STRING(" LEFT: ON       ");
        }
        else
        {
            LCD_DATA(0);
            LCD_STRING(" LEFT: OFF      ");
        }

        /* LCD ROW 4 */
        LCD_COMMAND(0xD4);

        if(right)
        {
            LCD_DATA(1);
            LCD_STRING(" RIGHT: ON      ");
        }
        else
        {
            LCD_DATA(1);
            LCD_STRING(" RIGHT: OFF     ");
        }

        /* BUZZER */
        if(left || right)
            IOSET0 = BUZ;
        else
            IOCLR0 = BUZ;

        delay_milliseconds(100);
    }
}