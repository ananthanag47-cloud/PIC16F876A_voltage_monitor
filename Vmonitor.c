/*
 * File:   Vmonitor.c
 * Author: Ananthan
 *
 * Created on 27 December, 2026, 2:59 PM
 */

// CONFIG
#pragma config FOSC = XT        // Oscillator Selection bits (XT oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = OFF        // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3 is digital I/O, HV on MCLR must be used for programming)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include <xc.h>
#define _XTAL_FREQ 4000000
void adc(void)
{   
    TRISA = 0X01;
    ADCON0 = 0X41;
    ADCON1 = 0X80;
}
int read_adc(void)
{
    int res;
    GO = 1;
    while(GO==1);
    res=(ADRESH<<8)| ADRESL;
    return res;
}
void transchar(char ch[])
{
    for(int i=0;ch[i]!='\0';i++)
    {
        TXREG = ch[i];
        while(TRMT == 0);
    }
}
void transdata(char ch)
{
    TXREG = ch;
    while(TRMT == 0);
}
void print_voltage(int result)
{
    unsigned int mv = (unsigned long)result*5000/1024;
    transchar("Voltage: ");
    transdata('0'+ mv/1000);
    transdata('.');
    transdata('0'+(mv/100)%10);
    transchar("V");
}
void main(void) {
    TXSTA = 0X24;
    RCSTA = 0X90;
    SPBRG = 25; 
    adc();
    int result;
    while(1)
    {
        result=read_adc();
        print_voltage(result);
        if(result<614)
        {
            transchar(" Voltage Level: Low\r\n");
        }
        else if(result>=614&&result<859)
        {
            transchar(" Voltage Level: Normal\r\n");
        }
        else 
        {
            transchar(" Voltage Level: High\r\n");
        }
        __delay_ms(500);
    }
    return;
}
