#include "header.h"

int main(void)
{
    CAN2_MSG m1;

    unsigned char status, left, right, i, j;
    unsigned char old_left = 0xFF;
    unsigned char old_right = 0xFF;

    // Configure LEDs as outputs
    IODIR0 |= leds;

    // Initially OFF (active-low LEDs)
    IOSET0 = leds;

    // Initialize CAN and UART
    can2_init();
    uart0_init(115200);

    uart0_tx_string("NODE 2 - INDICATOR RECEIVER\r\n");

    while(1)
    {
        can2_rx(&m1);

        if(m1.id == 0x100 && m1.rtr == 0 && m1.dlc >= 1)
        {
            status = m1.byteA;

            // Extract indicator status
            left  = (status & (1<<1)) ? 1 : 0;
            right = (status & (1<<2)) ? 1 : 0;

            // LEFT INDICATOR: LED 0 to LED 7
            if(left)
            {
                IOSET0 = leds;

                for(i=0; i<8; i++)
                {
                    IOCLR0 = 1<<i;
                    delay_milliseconds(100);
                }
            }

            // RIGHT INDICATOR: LED 7 to LED 0
            else if(right)
            {
                IOSET0 = leds;

                for(j=8; j>0; j--)
                {
                    IOCLR0 = 1<<(j-1);
                    delay_milliseconds(100);
                }
            }

            else
            {
                // Both indicators OFF
                IOSET0 = leds;
            }

            // UART: print only when status changes
            if(left != old_left)
            {
                uart0_tx_string("LEFT INDICATOR: ");

                if(left)
                    uart0_tx_string("ON\r\n");
                else
                    uart0_tx_string("OFF\r\n");

                old_left = left;
            }

            if(right != old_right)
            {
                uart0_tx_string("RIGHT INDICATOR: ");

                if(right)
                    uart0_tx_string("ON\r\n");
                else
                    uart0_tx_string("OFF\r\n");

                old_right = right;
            }
        }
    }
}