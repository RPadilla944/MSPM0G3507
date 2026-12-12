#include "ti/devices/msp/m0p/mspm0g350x.h"
#include "ti/driverlib/dl_common.h" // For DL_Common_delayCycles function
#include "stdio.h"

int main(void)
{ 
    // Set GPIOA
    GPIOA->GPRCM.RSTCTL = (0xB1 << 24) | (1 << 1) | (1 << 0);
    GPIOA->GPRCM.PWREN = (0x26 << 24) | (1 << 0);
    DL_Common_delayCycles(24);

    // Set GPIOB
    GPIOB->GPRCM.RSTCTL = (0xB1 << 24) | (1 << 1) | (1 << 0);
    GPIOB->GPRCM.PWREN = (0x26 << 24) | (1 << 0);
    DL_Common_delayCycles(24);

   // LED
    IOMUX->SECCFG.PINCM[18] = (1<<7) | (1<<0); // PA8
    GPIOA->DOE31_0 |= (1 << 8);                  

    //BUTTON PB21 (Right Board Switch) Pull Up
    IOMUX->SECCFG.PINCM[48] = (1 << 18) | (1 << 17) | (1 << 7) | (1 << 0);

    // INTERRUPT
    GPIOB->POLARITY31_16 = (2 << 10); // PB21 falling edge
    GPIOB->CPU_INT.ICLR = (1<<21);  // Clear Pin
    GPIOB->CPU_INT.IMASK = (1<<21); // Arm PB21 (1<<21) set flag
  
  NVIC->IP[0] = (NVIC->IP[0] & ~(3 << 6)) | (2 << 6);  // clear bits, set priority (bits 15,14)
  NVIC->ISER[0] = (1 << 1);            // Group1 interrupt IRQHandler

   __enable_irq();
int x = 0;
    while (1)
    {     
      x++;
      printf("%d\n", x);
      GPIOA->DOUT31_0 |= (1 << 8); // LED ON
      DL_Common_delayCycles(40000000); 
    }
}
void GROUP1_IRQHandler(void)
{ 
if (GPIOB->CPU_INT.IIDX==22) 
{
    GPIOA->DOUT31_0 &= ~(1 << 8); // LED OFF
    printf("paused\n");
    DL_Common_delayCycles(40000000); 
    GPIOB->CPU_INT.ICLR = (1<<21); // clear bit 18 flag

}
  
}

/*
For PB21:
- Pin offset = 21 - 16 = 5.
- Two bits per pin = 5 × 2 = 10.
- Falling edge = binary 10.
GPIOB->POLARITY31_16 = (2 << 10); // PB21 falling edge
*/
