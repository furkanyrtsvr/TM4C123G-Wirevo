#ifndef LCD_H
#define LCD_H

#include <stdint.h>

void Delay_ms(uint32_t ms);
void Delay_us(uint32_t us);
void LCD_Komut(uint8_t komut);
void LCD_Yarim(uint8_t komut);
void LCD_Karakter(char c);
void LCD_Yazi(const char *s);
void LCD_Git(uint8_t satir, uint8_t sutun);
void LCD_Temizle(void);
void LCD_Baslat(void);

#endif
