
#include "ti/devices/msp/m0p/mspm0g350x.h"
#include "ti_msp_dl_config.h"
#include "stdio.h"

// UART Tx FLAG
#define UART_TX_READY  (UART0->STAT & (1 << 7))

void UART_Tx(char data) 
{
    while (UART_TX_READY);  
    UART0->TXDATA = data;
}
void UART_SendString(const char *str);

int main(void) 
{

    // Set GPIOB
    GPIOB->GPRCM.RSTCTL = (0xB1 << 24) | (1 << 1) | (1 << 0);
    GPIOB->GPRCM.PWREN = (0x26 << 24) | (1 << 0);
    DL_Common_delayCycles(24);

    // // Configure UART0 (TX: PA10,  RX: PA11) [USB Cable to PC]
    UART0->GPRCM.RSTCTL = (0xB1 << 24) | (1 << 1) | (1 << 0);
    UART0->GPRCM.PWREN = (0x26 << 24) | (1 << 0);
    
    // Configure SW2 (PB21 - Pull-up falling edge trigger)
    IOMUX->SECCFG.PINCM[48] = (1 << 18) | (1 << 17) | (1 << 7) | (1 << 0);

   // UART TX on PA10 [USB cable to PC]
    IOMUX->SECCFG.PINCM[20] = (1 << 7) | (1 << 1);  

    // Configure UART clock
    UART0->CLKSEL = (1 << 3); // Select BUSCLK
    UART0->CLKDIV = 0;        // Divide by 0 for 8 bits

    // Baud rate configuration 115200
    UART0->IBRD = 17;       // Integer part of baud rate divisor
    UART0->FBRD = 24;       // Fractional part of baud rate divisor

    // Configure 8 data bits, no parity, 1 stop bit
    UART0->LCRH = (1 << 5) | (1 << 4);  

    // Enable FIFO (1 << 17), transmitter (1 << 4) , enable UART (1 << 0)
    UART0->CTL0 = (1 << 17) | (1 << 4) | (1 << 3) | (1 << 0); 

    while (1)
    {     
        if (!(GPIOB->DIN31_0 & (1 << 21)))
         {
            UART_SendString("Hello there!\r\n");
            DL_Common_delayCycles(400000);
        }
    }                                  
}
void UART_SendString(const char *str) 
{
    while (*str) 
    {
        UART_Tx(*str++);
    }
 }


