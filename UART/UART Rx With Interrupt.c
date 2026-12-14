

#include "ti/devices/msp/m0p/mspm0g350x.h"
#include "ti_msp_dl_config.h"
#include <stdint.h>
#include <stdio.h>

#define UART_RX_EMPTY (UART0->STAT & (1 << 2))

volatile uint8_t receivedData = 0;
volatile uint8_t rxFlag = 0;
volatile uint32_t rxCount = 0;

volatile char rxBuffer[32];
volatile uint8_t rxIndex = 0;
volatile uint8_t messageReady = 0;

void UART0_Init(void)
{
    UART0->GPRCM.RSTCTL = (0xB1 << 24) | (1 << 1) | (1 << 0);
    UART0->GPRCM.PWREN = (0x26 << 24) | (1 << 0);

    DL_Common_delayCycles(24);

    // PA11 UART0 RX
    IOMUX->SECCFG.PINCM[21] = (1 << 18) | (1 << 7) | (1 << 1);

    UART0->CLKSEL = (1 << 3);
    UART0->CLKDIV = 0;

    UART0->IBRD = 17;
    UART0->FBRD = 23;

    UART0->LCRH = (1 << 5) | (1 << 4);

    // Enable FIFO, receiver, UART
    UART0->CTL0 = (1 << 17) | (1 << 3) | (1 << 0);

    // RX interrupt threshold
    UART0->IFLS = 0;

    // Enable UART RX interrupt
    UART0->CPU_INT.IMASK = (1 << 10);

     // Clear any pending UART0 interrupt
    NVIC->ICPR[0] = (1U << 15);

    //NVIC
    NVIC->IP[15] = (NVIC->IP[15] & ~(3 << 6)) | (2 << 6);  // clear bits, set priority (bits 15,14)
    NVIC->ISER[0] = (1 << 15);            // IRQ 15

   __enable_irq();



}

int main(void)
{
    UART0_Init();

    while (1)
    {
        if (rxFlag)
        {
            rxFlag = 0;

            printf("Received: %c\r\n", receivedData);
        }
    }
}
void UART0_IRQHandler(void)
{
    while (!UART_RX_EMPTY)
    {
        receivedData = UART0->RXDATA;

        rxCount++;
        rxFlag = 1;
    }
}
/*
Upper level nvic setup

    NVIC_ClearPendingIRQ(UART0_INT_IRQn);
    NVIC_SetPriority(UART0_INT_IRQn, 2);
    NVIC_EnableIRQ(UART0_INT_IRQn);

    __enable_irq();
*/

