
#include "ti/devices/msp/m0p/mspm0g350x.h"
#include "ti/driverlib/dl_common.h"
#include "stdio.h"

int main(void)
{
    // Reset GPIOB
    GPIOB->GPRCM.RSTCTL = (0xB1 << 24) | (1 << 1) | (1 << 0);
    GPIOB->GPRCM.PWREN = (0x26 << 24) | (1 << 0);
    DL_Common_delayCycles(24);

    // LED PB20
    IOMUX->SECCFG.PINCM[47] = (1 << 7) | (1 << 0);
    GPIOB->DOE31_0 |= (1 << 20);
    
    // Button PB12 - Pull-down
    IOMUX->SECCFG.PINCM[28] = (1 << 18) | (1 << 16) | (1 << 7) | (1 << 0);

    while (1)
    {
        
     if ((GPIOB->DIN31_0 & (1 << 12)))
         {
             printf("pull down\n");
            GPIOB->DOUT31_0 |= (1 << 20); // LED ON
        }
         else
         {
      
             GPIOB->DOUT31_0 &= ~(1 << 20); // LED ON
         }
    }
    DL_Common_delayCycles(300000);
}
