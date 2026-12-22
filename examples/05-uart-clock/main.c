#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/uart.h"
#include "driverlib/timer.h"
#include "lcd.h"

// Saat Tiva'da ilerler. Bilgisayardan sadece ayarlamak icin saat gonderilir.
int saat = 0, dakika = 0, saniye = 0;
char gelenSaat[9];
char gelenYazi[17];
char tur = 0;
int adet = 0;

void SaatMetni(char *ekran)
{
    ekran[0] = '0' + saat / 10;
    ekran[1] = '0' + saat % 10;
    ekran[2] = ':';
    ekran[3] = '0' + dakika / 10;
    ekran[4] = '0' + dakika % 10;
    ekran[5] = ':';
    ekran[6] = '0' + saniye / 10;
    ekran[7] = '0' + saniye % 10;
    ekran[8] = 0;
}

void SaatiYaz(void)
{
    char ekran[9];
    SaatMetni(ekran);
    LCD_Git(1, 0);
    LCD_Yazi(ekran);
}

void BirSaniye(void)
{
    saniye++;
    if (saniye == 60) {
        saniye = 0;
        dakika++;
        if (dakika == 60) {
            dakika = 0;
            saat++;
            if (saat == 24) saat = 0;
        }
    }
    SaatiYaz();
}

void SaatAyarla(void)
{
    int i, s, d, sn;
    if (gelenSaat[2] != ':' || gelenSaat[5] != ':') return;
    for (i = 0; i < 8; i++) {
        if (i != 2 && i != 5 &&
            (gelenSaat[i] < '0' || gelenSaat[i] > '9')) return;
    }
    s = (gelenSaat[0]-'0')*10 + gelenSaat[1]-'0';
    d = (gelenSaat[3]-'0')*10 + gelenSaat[4]-'0';
    sn = (gelenSaat[6]-'0')*10 + gelenSaat[7]-'0';
    if (s > 23 || d > 59 || sn > 59) return;
    saat = s;
    dakika = d;
    saniye = sn;
    // Yeni saatin ilk saniyesi tam bir saniye sonra ilerlesin.
    TimerDisable(TIMER0_BASE, TIMER_A);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet()-1);
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    TimerEnable(TIMER0_BASE, TIMER_A);
    SaatiYaz();
}

void VeriAl(char c)
{
    // # sonrasi 8 karakter saat; * sonrasi satir sonuna kadar yazi.
    if (c == '#' || c == '*') {
        tur = c;
        adet = 0;
    }
    else if (tur == '#') {
        gelenSaat[adet++] = c;
        if (adet == 8) {
            gelenSaat[8] = 0;
            tur = 0;
            SaatAyarla();
        }
    }
    else if (tur == '*') {
        if (c == '\n') {
            gelenYazi[adet] = 0;
            // Eski uzun yazidan karakter kalmasin diye alt satiri sil.
            LCD_Git(2, 0);
            LCD_Yazi("                ");
            LCD_Git(2, 0);
            LCD_Yazi(gelenYazi);
            tur = 0;
        }
        else if (c >= 32 && c <= 126 && adet < 16) {
            gelenYazi[adet++] = c;
        }
    }
}

// SW2 = PF0, basildiginda 0 okunur. Basili tutunca tekrar gondermez.
void SW2Kontrol(void)
{
    static bool onceki = false, kararli = false;
    static uint32_t degisimZamani = 0;
    static char basmaSaati[9];
    bool basili;
    uint32_t simdi;
    int i;

    basili = (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_0) == 0);
    simdi = TimerValueGet(TIMER1_BASE, TIMER_A);
    if (basili != onceki) {
        onceki = basili;
        degisimZamani = simdi;
        if (basili) SaatMetni(basmaSaati);
    }
    // Timer1 asagi sayar. 20 ms kararli kalan buton durumunu kabul et.
    // Bekleme kullanmayiz; saat ve seri port calismaya devam eder.
    if (basili != kararli &&
        (uint32_t)(degisimZamani - simdi) >= SysCtlClockGet()/50) {
        kararli = basili;
        if (kararli) {
            for (i = 0; i < 8; i++) UARTCharPut(UART0_BASE, basmaSaati[i]);
            UARTCharPut(UART0_BASE, '\n');
        }
    }
}

int main(void)
{
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL |
                   SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    // Onceki LCD baglantisi ayni: RS=PB0, E=PB1, D4..D7=PB4..PB7.
    // LCD'nin RW ucu GND'ye bagli olmali.
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) { }
    GPIOPinTypeGPIOOutput(GPIO_PORTB_BASE, 0xF3);
    GPIOPinWrite(GPIO_PORTB_BASE, 0xF3, 0);
    LCD_Baslat();

    // Hocanin zipindeki UART0 ayarlari: PA0=RX, PA1=TX, 9600 baud.
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0)) { }
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA)) { }
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);
    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600,
        UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE);
    UARTFIFOEnable(UART0_BASE);
    UARTEnable(UART0_BASE);

    // PF0 kilitli gelir. SW2 icin kilidi acip pull-up giris yap.
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) { }
    GPIOUnlockPin(GPIO_PORTF_BASE, GPIO_PIN_0);
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, GPIO_PIN_0);
    GPIOPadConfigSet(GPIO_PORTF_BASE, GPIO_PIN_0,
                     GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);

    // Timer1 sadece butondaki mekanik titremeyi olcmek icin serbest sayar.
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER1);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER1)) { }
    TimerConfigure(TIMER1_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER1_BASE, TIMER_A, 0xFFFFFFFF);
    TimerEnable(TIMER1_BASE, TIMER_A);

    // Timer0 her saniyede bayrak verir. Kesme kullanmadan kontrol ediyoruz.
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) { }
    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet()-1);
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    SaatiYaz();
    TimerEnable(TIMER0_BASE, TIMER_A);

    while (1) {
        SW2Kontrol();
        if (TimerIntStatus(TIMER0_BASE, false) & TIMER_TIMA_TIMEOUT) {
            TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
            BirSaniye();
        }
        // Veri beklerken durmayiz; saat ve seri port birlikte kontrol edilir.
        if (UARTCharsAvail(UART0_BASE)) {
            VeriAl((char)UARTCharGetNonBlocking(UART0_BASE));
        }
    }
}
