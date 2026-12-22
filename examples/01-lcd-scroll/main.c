#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

void Delay_ms(uint32_t ms){
    uint32_t a;
    a = SysCtlClockGet();
    SysCtlDelay((a/3000)*ms);
}

void Delay_us(uint32_t us){
    uint32_t a;
    a = SysCtlClockGet();
    SysCtlDelay((a/3000000)*us);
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

int main(void)
{
    int i;
    SysCtlClockSet(SYSCTL_SYSDIV_5|SYSCTL_USE_PLL|SYSCTL_XTAL_16MHZ|SYSCTL_OSC_MAIN);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    Delay_ms(1);
    GPIOPinTypeGPIOOutput(GPIO_PORTB_BASE,243);
    GPIOPinWrite(GPIO_PORTB_BASE,243,0x00);

    LCD_Baslat();

    while(1) {
        LCD_Temizle();

        LCD_Git(1, 0);
        LCD_Yazi("FURKAN YURTSEVER");

        LCD_Git(2, 3);
        LCD_Yazi("1234567890");

        LCD_Git(2, 0);
        LCD_Komut(0x0F);
        Delay_ms(500);
        LCD_Komut(0x0C);

        Delay_ms(2000);
        LCD_Temizle();

        LCD_Git(2, 15);
        LCD_Yazi("MIKROISLEMCI");

        for (i = 0; i < 27; i++) {
            Delay_ms(300);
            LCD_Komut(0x18);
        }
    }
}
