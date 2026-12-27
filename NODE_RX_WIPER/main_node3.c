#include "header.h"

int main(void)
{
    CAN2_MSG m1;

    unsigned char status;
    unsigned char wiper = 0;
    unsigned char old_wiper = 0xFF;

    unsigned int count = 0;
    unsigned char position = 0;

    /* INITIALIZE CAN AND UART */
    can2_init();
    uart0_init(115200);

    uart0_tx_string("NODE 3 - WIPER RECEIVER\r\n");

    /* P0.21 AS PWM5 */
    PINSEL1 &= ~(3<<10);
    PINSEL1 |= (1<<10);

    /* PWM INITIALIZATION */
    PWMTCR = 0x02;

    PWMPR = 59;

    /* 20 ms period */
    PWMMR0 = 20000;

    /* Initial position: approximately 0 degree */
    PWMMR5 = 1000;

    /* ENABLE PWM5 */
    PWMPCR = (1<<13);

    /* RESET COUNTER ON MR0 */
    PWMMCR = 0x02;

    /* LATCH MATCH VALUES */
    PWMLER = (1<<0) | (1<<5);

    /* ENABLE PWM AND COUNTER */
    PWMTCR = 0x09;

    while(1)
    {
        /* RECEIVE CAN DATA */
        can2_rx(&m1);

        if(m1.id == 0x100 &&
           m1.rtr == 0 &&
           m1.dlc >= 1)
        {
            status = m1.byteA;

            /* EXTRACT WIPER STATUS */
            wiper = (status & (1<<0)) ? 1 : 0;

            /* UART STATUS */
            if(wiper != old_wiper)
            {
                uart0_tx_string("WIPER STATUS: ");

                if(wiper)
                    uart0_tx_string("ON\r\n");
                else
                    uart0_tx_string("OFF\r\n");

                old_wiper = wiper;
            }
        }

        /* SERVO CONTROL */
        if(wiper)
        {
            count++;

            if(count >= 5)
            {
                count = 0;

                if(position == 0)
                {
                    PWMMR5 = 2000;
                    position = 1;
                }
                else
                {
                    PWMMR5 = 1000;
                    position = 0;
                }

                PWMLER = (1<<5);
            }
        }
        else
        {
            count = 0;
            position = 0;

            PWMMR5 = 1000;

            PWMLER = (1<<5);
        }
    }
}