#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"
#include "inc/tm4c123gh6pm.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"

// Saat deðiþkenleri
int saat = 0;
int dak = 0;
int sn = 0;

// 0: Saat çalýþýyor
// 1: Saat ayarlanýyor
// 2: Dakika ayarlanýyor
// 3: Saniye ayarlanýyor
int mod = 0;

// Timer her 10 ms'de bir çalýþacak.
int saniye_sayaci = 0;
int basili_tutma = 0;
int artirma_sayaci = 0;

// Buton durumlarý: 0 býrakýlmýþ, 1 basýlý
int pf0 = 0;
int pf4 = 0;

// Buton titreþimini önleyen sayaçlar
int pf0_sayac = 0;
int pf4_sayac = 0;

// Ayara girerken PF0'ýn önce býrakýlmasýný saðlar.
int birak_bekle = 0;

// Ekran sadece gerektiðinde güncellensin.
int ekran_yenile = 1;


// ---------------- GECÝKME FONKSÝYONLARI ----------------

void Delay_ms(uint32_t ms)
{
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}

void Delay_us(uint32_t us)
{
    SysCtlDelay((SysCtlClockGet() / 3000000) * us);
}


// ---------------- LCD FONKSÝYONLARI ----------------

void LCD_Komut(uint8_t komut)
{
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_0, 0x00);

    // Üst 4 bit
    GPIOPinWrite(GPIO_PORTB_BASE, 0xF0, komut & 0xF0);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x02);
    Delay_us(2);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x00);

    // Alt 4 bit
    GPIOPinWrite(GPIO_PORTB_BASE, 0xF0, (komut & 0x0F) << 4);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x02);
    Delay_us(2);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x00);

    Delay_us(50);
}

void LCD_Yarim(uint8_t komut)
{
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_0, 0x00);
    GPIOPinWrite(GPIO_PORTB_BASE, 0xF0, komut & 0xF0);

    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x02);
    Delay_us(2);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x00);

    Delay_us(50);
}

void LCD_Karakter(char c)
{
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_0, 0x01);

    // Üst 4 bit
    GPIOPinWrite(GPIO_PORTB_BASE, 0xF0, c & 0xF0);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x02);
    Delay_us(2);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x00);

    // Alt 4 bit
    GPIOPinWrite(GPIO_PORTB_BASE, 0xF0, (c & 0x0F) << 4);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x02);
    Delay_us(2);
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_1, 0x00);

    Delay_us(50);
}

void LCD_Yazi(const char *s)
{
    while (*s)
    {
        LCD_Karakter(*s);
        s++;
    }
}

void LCD_Git(uint8_t satir, uint8_t sutun)
{
    if (satir == 1)
        LCD_Komut(0x80 + sutun);

    else if (satir == 2)
        LCD_Komut(0xC0 + sutun);
}

void LCD_Temizle(void)
{
    LCD_Komut(0x01);
    Delay_ms(2);
}

void LCD_Baslat(void)
{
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


// ---------------- SEÇÝLÝ SAYIYI ARTIRMA ----------------

void SayiyiArtir(void)
{
    if (mod == 1)
    {
        saat++;

        if (saat == 24)
            saat = 0;
    }
    else if (mod == 2)
    {
        dak++;

        if (dak == 60)
            dak = 0;
    }
    else if (mod == 3)
    {
        sn++;

        if (sn == 60)
            sn = 0;
    }

    ekran_yenile = 1;
}


// ---------------- TIMER KESMESÝ ----------------

void timerkesmesifonk(void)
{
    int pf0_okunan;
    int pf4_okunan;

    // Yeni basýþ varsa sadece bu turda 1 olacak.
    int pf0_yeni = 0;
    int pf4_yeni = 0;

    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);

    // NORMAL SAAT SAYIMI
    if (mod == 0)
    {
        saniye_sayaci++;

        // 100 tane 10 ms = 1 saniye
        if (saniye_sayaci == 100)
        {
            saniye_sayaci = 0;
            sn++;

            if (sn == 60)
            {
                sn = 0;
                dak++;

                if (dak == 60)
                {
                    dak = 0;
                    saat++;

                    if (saat == 24)
                        saat = 0;
                }
            }

            ekran_yenile = 1;
        }
    }

    // BUTONLARI OKU
    // Buton basýlýysa okunan deðiþkeni 1 yap.
    pf0_okunan = 0;
    pf4_okunan = 0;

    if (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_0) == 0)
        pf0_okunan = 1;

    if (GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0)
        pf4_okunan = 1;

    // PF0 TÝTREÞÝM FÝLTRESÝ
    // Durum 3 kez ayný okunursa deðiþikliði kabul et.
    // 3 x 10 ms = 30 ms
    if (pf0_okunan != pf0)
    {
        pf0_sayac++;

        if (pf0_sayac == 3)
        {
            pf0 = pf0_okunan;
            pf0_sayac = 0;

            if (pf0 == 1)
                pf0_yeni = 1;
        }
    }
    else
    {
        pf0_sayac = 0;
    }

    // PF4 TÝTREÞÝM FÝLTRESÝ
    if (pf4_okunan != pf4)
    {
        pf4_sayac++;

        if (pf4_sayac == 3)
        {
            pf4 = pf4_okunan;
            pf4_sayac = 0;

            if (pf4 == 1)
                pf4_yeni = 1;
        }
    }
    else
    {
        pf4_sayac = 0;
    }

    // PF0 býrakýldýysa sayaçlarý sýfýrla.
    if (pf0 == 0)
    {
        basili_tutma = 0;
        artirma_sayaci = 0;
        birak_bekle = 0;
    }

    // NORMAL MOD: PF0'A 3 SANÝYE BASILMASINI KONTROL ET
    if (mod == 0)
    {
        if (pf0 == 1)
        {
            basili_tutma++;

            // 300 x 10 ms = 3 saniye
            if (basili_tutma == 300)
            {
                saat = 0;
                dak = 0;
                sn = 0;

                mod = 1;
                saniye_sayaci = 0;
                basili_tutma = 0;

                // Sayýyý artýrmadan önce PF0 býrakýlsýn.
                birak_bekle = 1;
                ekran_yenile = 1;
            }
        }
    }

    // AYAR MODU
    else
    {
        // PF4: Seçili alaný onayla.
        if (pf4_yeni == 1)
        {
            mod++;

            // Saat -> dakika -> saniye -> normal çalýþma
            if (mod == 4)
            {
                mod = 0;
                saniye_sayaci = 0;
                basili_tutma = 0;
            }

            // PF0 basýlýysa yeni alanda artýrmadan önce býrakýlsýn.
            birak_bekle = pf0;
            artirma_sayaci = 0;
            ekran_yenile = 1;
        }

        // PF0: Seçili sayýyý artýr.
        else if (birak_bekle == 0)
        {
            if (pf0_yeni == 1)
            {
                SayiyiArtir();
                artirma_sayaci = 0;
            }
            else if (pf0 == 1)
            {
                artirma_sayaci++;

                // Ýlk tekrardan önce 500 ms bekle.
                if (artirma_sayaci == 50)
                {
                    SayiyiArtir();

                    // Sonraki artýþ 20 tur sonra olsun.
                    // 20 x 10 ms = 200 ms
                    artirma_sayaci = 30;
                }
            }
        }
    }
}


// ---------------- ANA PROGRAM ----------------

int main(void)
{
    // Ekrana yazýlacak bilgilerin kopyalarý
    int yaz_saat = 0;
    int yaz_dak = 0;
    int yaz_sn = 0;
    int yaz_mod = 0;
    int yazdir = 0;

    // Sistem saati: 40 MHz
    SysCtlClockSet(SYSCTL_SYSDIV_5 |
                   SYSCTL_USE_PLL |
                   SYSCTL_XTAL_16MHZ |
                   SYSCTL_OSC_MAIN);

    // Portlarý ve timer'ý aç.
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);

    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {}
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) {}

    // LCD pinleri: PB0, PB1, PB4, PB5, PB6, PB7
    GPIOPinTypeGPIOOutput(GPIO_PORTB_BASE, 0xF3);
    GPIOPinWrite(GPIO_PORTB_BASE, 0xF3, 0x00);

    // PF0 kilidini aç.
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R |= 0x01;

    // Buton giriþleri
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE,
                         GPIO_PIN_0 | GPIO_PIN_4);

    GPIOPadConfigSet(GPIO_PORTF_BASE,
                     GPIO_PIN_0 | GPIO_PIN_4,
                     GPIO_STRENGTH_4MA,
                     GPIO_PIN_TYPE_STD_WPU);

    LCD_Baslat();

    // Timer: Her 10 ms'de bir kesme
    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A,
                 (SysCtlClockGet() / 100) - 1);

    TimerIntRegister(TIMER0_BASE, TIMER_A, timerkesmesifonk);
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntEnable(INT_TIMER0A);

    IntMasterEnable();
    TimerEnable(TIMER0_BASE, TIMER_A);

    while (1)
    {
        // Bilgileri kopyalarken timer araya girmesin.
        IntMasterDisable();

        yazdir = ekran_yenile;

        if (yazdir == 1)
        {
            yaz_saat = saat;
            yaz_dak = dak;
            yaz_sn = sn;
            yaz_mod = mod;

            ekran_yenile = 0;
        }

        IntMasterEnable();

        // LCD iþlemlerini kesmenin dýþýnda yap.
        if (yazdir == 1)
        {
            LCD_Git(1, 4);

            LCD_Karakter((yaz_saat / 10) + '0');
            LCD_Karakter((yaz_saat % 10) + '0');
            LCD_Karakter(':');

            LCD_Karakter((yaz_dak / 10) + '0');
            LCD_Karakter((yaz_dak % 10) + '0');
            LCD_Karakter(':');

            LCD_Karakter((yaz_sn / 10) + '0');
            LCD_Karakter((yaz_sn % 10) + '0');

            // Ýkinci satýrý temizle.
            LCD_Git(2, 0);
            LCD_Yazi("                ");
            LCD_Git(2, 0);

            if (yaz_mod == 0)
                LCD_Yazi("Saat calisiyor");

            else if (yaz_mod == 1)
                LCD_Yazi("Saat ayari");

            else if (yaz_mod == 2)
                LCD_Yazi("Dakika ayari");

            else if (yaz_mod == 3)
                LCD_Yazi("Saniye ayari");
        }
    }
}
