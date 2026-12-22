#include <stdbool.h>
#include <stdint.h>
#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/adc.h"
#include "driverlib/interrupt.h"
#include "driverlib/gpio.h"
#include "driverlib/timer.h"
#include "driverlib/uart.h"
#include "driverlib/pin_map.h"

#include "lcd.h"

uint32_t gelendata[8];
volatile uint32_t ortalamadegerTs;
volatile uint32_t ortalamadegerLm;

volatile uint32_t tempTs;
volatile uint32_t tempLm;

volatile uint32_t kesmeSayisi = 0;
volatile uint32_t timerSayisi = 0;

char saat[9];
char yazi[11];
int i;

volatile uint32_t toplamSaniye = 0;

int s;
int d;
int sn;

void RxAl(void)
{
    char gelen;
    int i;

    if (UARTCharsAvail(UART0_BASE))
    {
        gelen = UARTCharGet(UART0_BASE);

        if (gelen == '#')
        {
            for (i = 0; i < 8; i++)
                saat[i] = UARTCharGet(UART0_BASE);

            saat[8] = '\0';

            s = (saat[0] - '0') * 10 + (saat[1] - '0');
            d = (saat[3] - '0') * 10 + (saat[4] - '0');
            sn = (saat[6] - '0') * 10 + (saat[7] - '0');

            toplamSaniye = s * 3600 + d * 60 + sn;
        }
        else if (gelen == '*')
        {
            i = 0;
            gelen = UARTCharGet(UART0_BASE);

            while (gelen != '\n' && gelen != '\r')
            {
                if (i < 10)
                {
                    yazi[i] = gelen;
                    i++;
                }

                gelen = UARTCharGet(UART0_BASE);
            }

            yazi[i] = '\0';

            LCD_Git(2, 0);
            LCD_Yazi("          ");
            LCD_Git(2, 0);
            LCD_Yazi(yazi);
        }
    }
}

void saatdevam(void)
{
    s = toplamSaniye / 3600;
    d = (toplamSaniye / 60) % 60;
    sn = toplamSaniye % 60;

    LCD_Git(1, 0);
    LCD_Karakter(s / 10 + '0');
    LCD_Karakter(s % 10 + '0');
    LCD_Karakter(':');
    LCD_Karakter(d / 10 + '0');
    LCD_Karakter(d % 10 + '0');
    LCD_Karakter(':');
    LCD_Karakter(sn / 10 + '0');
    LCD_Karakter(sn % 10 + '0');
}

void timerkesmesifonk(void)
{
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    ADCProcessorTrigger(ADC0_BASE, 0);
    timerSayisi++;

    toplamSaniye++;

    if (toplamSaniye == 86400)
    {
        toplamSaniye = 0;
    }
}

void adckesme()
{
    kesmeSayisi++;
    ADCSequenceDataGet(ADC0_BASE, 0, gelendata);
    ortalamadegerTs = (gelendata[0] + gelendata[1] + gelendata[2] + gelendata[3]) / 4;
    tempTs = (1475 - ((2475 * ortalamadegerTs) / 4096));

    ortalamadegerLm = (gelendata[4] + gelendata[5] + gelendata[6] + gelendata[7]) / 4;
    // LM35DZ: 10 mV/deg C, so millivolts equal tenths of a degree C.
    // Round the 12-bit ADC reading using the nominal 3.3 V reference.
    tempLm = (ortalamadegerLm * 3300u + 2048u) / 4096u;
    ADCIntClear(ADC0_BASE, 0);
}

int main(void)
{
    uint32_t sonTimer = 0;

    SysCtlClockSet(SYSCTL_SYSDIV_4 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {}

    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0)) {}

    //ekran pinleri
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}

    GPIOPinTypeGPIOOutput(GPIO_PORTB_BASE, 0xF3);
    GPIOPinWrite(GPIO_PORTB_BASE, 0xF3, 0);
    //

    //Lm35dz
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOE)) {}
    GPIOPinTypeADC(GPIO_PORTE_BASE, GPIO_PIN_3);
    //

    //UART
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0)) {}

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA)) {}
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);

    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);
    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600, UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE);

    UARTEnable(UART0_BASE);
    //

    //timerkesmesi
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) {}

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1);
    TimerIntRegister(TIMER0_BASE, TIMER_A, timerkesmesifonk);
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    //

    // Dahili sicaklik sensoru ve harici LM35DZ
    ADCSequenceConfigure(ADC0_BASE, 0, ADC_TRIGGER_PROCESSOR, 0);

    ADCSequenceStepConfigure(ADC0_BASE, 0, 0, ADC_CTL_TS);
    ADCSequenceStepConfigure(ADC0_BASE, 0, 1, ADC_CTL_TS);
    ADCSequenceStepConfigure(ADC0_BASE, 0, 2, ADC_CTL_TS);
    ADCSequenceStepConfigure(ADC0_BASE, 0, 3, ADC_CTL_TS);     // Dahili sicaklik
    ADCSequenceStepConfigure(ADC0_BASE, 0, 4, ADC_CTL_CH0);
    ADCSequenceStepConfigure(ADC0_BASE, 0, 5, ADC_CTL_CH0);
    ADCSequenceStepConfigure(ADC0_BASE, 0, 6, ADC_CTL_CH0);
    ADCSequenceStepConfigure(ADC0_BASE, 0, 7, ADC_CTL_CH0 | ADC_CTL_IE | ADC_CTL_END);

    ADCSequenceEnable(ADC0_BASE, 0);

    ADCIntRegister(ADC0_BASE, 0, adckesme);
    ADCIntClear(ADC0_BASE, 0);
    ADCIntEnable(ADC0_BASE, 0);

    IntEnable(INT_TIMER0A);
    IntEnable(INT_ADC0SS0);
    IntMasterEnable();

    TimerEnable(TIMER0_BASE, TIMER_A);

    ADCProcessorTrigger(ADC0_BASE, 0);

    SysCtlDelay(SysCtlClockGet() / 30); // LCD acilis beklemesi (~100ms)
    LCD_Baslat();
    LCD_Temizle();

    while (1)
    {
        if (timerSayisi != sonTimer)
        {
            sonTimer = timerSayisi;

            uint32_t sicaklikTs = tempTs;
            uint32_t sicaklikLm = tempLm;

            LCD_Git(1, 11);
            LCD_Karakter((sicaklikTs / 100) + '0');
            LCD_Karakter(((sicaklikTs / 10) % 10) + '0');
            LCD_Karakter(',');
            LCD_Karakter((sicaklikTs % 10) + '0');
            LCD_Yazi("C");

            LCD_Git(2, 10);
            LCD_Karakter(sicaklikLm >= 1000u ? '0' + (sicaklikLm / 1000u) : ' ');
            LCD_Karakter(((sicaklikLm / 100) % 10) + '0');
            LCD_Karakter(((sicaklikLm / 10) % 10) + '0');
            LCD_Karakter(',');
            LCD_Karakter((sicaklikLm % 10) + '0');
            LCD_Yazi("C");

            if (sicaklikLm >= 1000u)
                UARTCharPut(UART0_BASE, '0' + (sicaklikLm / 1000u));
            UARTCharPut(UART0_BASE, ((sicaklikLm / 100) % 10) + '0');
            UARTCharPut(UART0_BASE, ((sicaklikLm / 10) % 10) + '0');
            UARTCharPut(UART0_BASE, ',');
            UARTCharPut(UART0_BASE, (sicaklikLm % 10) + '0');
            UARTCharPut(UART0_BASE, 'C');
            UARTCharPut(UART0_BASE, '\n');

            saatdevam();
        }

        RxAl();
    }
}
