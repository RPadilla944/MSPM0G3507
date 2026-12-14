
#include "ti/devices/msp/m0p/mspm0g350x.h"
#include "ti_msp_dl_config.h"
#include <stdint.h>

// UART RX flag
#define UART_RX_EMPTY (UART0->STAT & (1 << 2))

volatile uint8_t receivedData;
volatile uint32_t rxCount = 0;

// UART Initialization
void UART0_Init(void)
{
    // Set UART0
    UART0->GPRCM.RSTCTL = (0xB1 << 24) | (1 << 1) | (1 << 0);
    UART0->GPRCM.PWREN = (0x26 << 24) | (1 << 0);

    DL_Common_delayCycles(24);

    // Configure PA11 as UART0 RX
    IOMUX->SECCFG.PINCM[21] = (1 << 18) | (1 << 7) | (1 << 1);

    // Configure UART clock
    UART0->CLKSEL = (1 << 3); // Select BUSCLK
    UART0->CLKDIV = 0;     // Divide by 0 for 8 bits

    // Baud rate configuration 115200
    UART0->IBRD = 17;
    UART0->FBRD = 23;

    // 8-bit, no parity, 1 stop bit
    UART0->LCRH = (1 << 5) | (1 << 4);

    // Enable FIFO (1 << 17), receiver (1 << 3) , enable UART (1 << 0)
    UART0->CTL0 = (1 << 17) | (1 << 3) | (1 << 0);
}

// Receive one character
uint8_t UART0_Receive(void)
{
    // Wait until RX FIFO has data
    while (UART_RX_EMPTY);

    // Read received character
    return (uint8_t)UART0->RXDATA;
}

int main(void)
{
    UART0_Init();

    while (1)
    {
        receivedData = UART0_Receive();
        rxCount++;
        printf("Received: %c\r\n", receivedData);
    }
}
