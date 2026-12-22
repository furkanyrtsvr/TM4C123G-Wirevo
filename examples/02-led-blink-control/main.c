#include <stdint.h>
#include <stdbool.h>
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_memmap.h"
#include "inc/tm4c123gh6pm.h"

uint32_t led_delay = 500;

uint32_t basildi_0 = 0;
uint32_t basildi_4 = 0;

void Delay_ms(uint32_t ms){
    uint32_t a;
    a = SysCtlClockGet();
    SysCtlDelay((a/3000)*ms);
}


void Buton_0_led(void) {

    if (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_0) == 0) {

        if (basildi_0 == 1) return; // EKLENDÝ: Bu basýþ zaten sayýldý

        Delay_ms(20);

        if (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_0) == 0) {

            if (led_delay >= 200) {
                led_delay -= 100;
            } else {
                led_delay = 100;
            }

            basildi_0 = 1; // EKLENDÝ: Basýþý saydýk
            // Buradaki býrakmayý bekleyen while kaldýrýldý.
        }
    }
    else if (basildi_0 == 1) { // EKLENDÝ: Buton býrakýldý mý?
        Delay_ms(20);

        if (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_0) != 0) {
            basildi_0 = 0; // Yeni basýþa hazýr
        }
    }
}

void Buton_4_led(void) {

    if (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0) {

        if (basildi_4 == 1) return; // EKLENDÝ: Bu basýþ zaten sayýldý

        Delay_ms(20);

        if (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0) {

            if (led_delay <= 1900) {
                led_delay += 100;
            } else {
                led_delay = 2000;
            }

            basildi_4 = 1; // EKLENDÝ: Basýþý saydýk
            // while (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_0) == 0); kaldirildi
        }
    }
    else if (basildi_4 == 1) { // EKLENDÝ: Buton býrakýldý mý?
        Delay_ms(20);

        if (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) != 0) {
            basildi_4 = 0; // Yeni basýþa hazýr
        }
    }
}



void Led_Bekle(void)
{
    uint32_t gecen = 0;

    while (gecen < led_delay)
    {
        Buton_0_led();
        Buton_4_led();

        Delay_ms(10);
        gecen += 10;
    }
}


int main(void){

    SysCtlClockSet(SYSCTL_SYSDIV_5|SYSCTL_USE_PLL|SYSCTL_XTAL_16MHZ|SYSCTL_OSC_MAIN);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);

    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R |= 0x01;  // Kilidi açýlan PF0'ý yetkilendir
    GPIO_PORTF_DEN_R |= 0x1F;


    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, GPIO_PIN_1);
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, GPIO_PIN_0 | GPIO_PIN_4);
    GPIOPadConfigSet(GPIO_PORTF_BASE, GPIO_PIN_0 | GPIO_PIN_4, GPIO_STRENGTH_4MA, GPIO_PIN_TYPE_STD_WPU);

    while (1)
    {
        GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1);
        Led_Bekle();

        GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, 0);
        Led_Bekle();
    }
}
