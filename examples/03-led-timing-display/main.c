#include <stdint.h>
#include <stdbool.h>
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_memmap.h"
#include "inc/tm4c123gh6pm.h"

uint32_t led_delay = 500;

uint32_t basildi_0 = 0;
uint32_t basildi_4 = 0;

uint32_t sure = 0;

uint32_t a;

void Delay_ms(uint32_t ms){
    a = SysCtlClockGet();
    SysCtlDelay((a/3000)*ms);
}

void Delay_us(uint32_t us){
    a = SysCtlClockGet();
    SysCtlDelay((a/3000000)*us);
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


void LCD_Komut(uint8_t komut){
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_0, 0x00);

    // ust 4 bit
    GPIOPinWrite(GPIO_PORTB_BASE, 0xF0, komut & 0xF0);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x02);
    Delay_us(2);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x00);

    // alt 4 bit
    GPIOPinWrite(GPIO_PORTB_BASE, 0xF0, (komut & 0x0F) << 4);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x02);
    Delay_us(2);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x00);
    Delay_us(50);
}

void LCD_Yarim(uint8_t komut){
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_0, 0x00);
    GPIOPinWrite(GPIO_PORTB_BASE, 0xF0, komut & 0xF0);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x02);
    Delay_us(2);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x00);
    Delay_us(50);
}

void LCD_Karakter(char c){
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_0, 0x01);

    // ust 4 bit
    GPIOPinWrite(GPIO_PORTB_BASE, 0xF0, c & 0xF0);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x02);
    Delay_us(2);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x00);

    // alt 4 bit
    GPIOPinWrite(GPIO_PORTB_BASE, 0xF0, (c & 0x0F) << 4);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x02);
    Delay_us(2);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x00);
    Delay_us(50);
}

void LCD_Yazi(const char *s){
    while (*s) {
        LCD_Karakter(*s);
        s++;
    }
}

void LCD_Git(uint8_t satir, uint8_t sutun){
    if (satir == 1){
        LCD_Komut(0x80 + sutun);
    }
    else if (satir == 2){
        LCD_Komut(0xC0 + sutun);
    }
}

void LCD_Temizle(){
    LCD_Komut(0x01);
    Delay_ms(2);
}

void LCD_Baslat(){
    Delay_ms(50);
    LCD_Yarim(0x30);
    Delay_ms(5);
    LCD_Yarim(0x30);
    Delay_ms(5);
    LCD_Yarim(0x30);
    Delay_us(150);

    LCD_Yarim(0x20);
    Delay_us(150);
    LCD_Komut(0x28);
    LCD_Komut(0x0C);
    LCD_Komut(0x06);
    LCD_Temizle();
}

void Led_Bekle(void)
{
    uint32_t gecen = 0;

    while (gecen < led_delay)
    {
        Buton_0_led();
        Buton_4_led();



        LCD_Git(1, 2);
        LCD_Yazi("SURE: ");

        LCD_Git(1, 8);

        LCD_Karakter('0' + (gecen / 1000) % 10);
        LCD_Karakter('0' + (gecen / 100) % 10);
        LCD_Karakter('0' + (gecen / 10) % 10);
        LCD_Karakter('0' + gecen % 10);

        LCD_Yazi("ms");


        LCD_Git(2, 2);
        LCD_Yazi("MOD:  ");

        LCD_Karakter('0' + (led_delay / 1000) % 10);
        LCD_Karakter('0' + (led_delay / 100) % 10);
        LCD_Karakter('0' + (led_delay / 10) % 10);
        LCD_Karakter('0' + led_delay % 10);

        LCD_Yazi("ms");

        Delay_ms(10);
        gecen += 10;
    }
}





int main(void){

    SysCtlClockSet(SYSCTL_SYSDIV_5|SYSCTL_USE_PLL|SYSCTL_XTAL_16MHZ|SYSCTL_OSC_MAIN);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    Delay_ms(1);


    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R |= 0x01;  // Kilidi açýlan PF0'ý yetkilendir
    GPIO_PORTF_DEN_R |= 0x1F;


    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, GPIO_PIN_1);
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, GPIO_PIN_0 | GPIO_PIN_4);
    GPIOPadConfigSet(GPIO_PORTF_BASE, GPIO_PIN_0 | GPIO_PIN_4, GPIO_STRENGTH_4MA, GPIO_PIN_TYPE_STD_WPU);

    GPIOPinTypeGPIOOutput(GPIO_PORTB_BASE,243);
    GPIOPinWrite(GPIO_PORTB_BASE,243,0x00);

    LCD_Baslat();

    LCD_Temizle();
    Delay_ms(10);

    while (1)
    {

        GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1);
        Led_Bekle();

        GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, 0);
        Led_Bekle();
    }
}
