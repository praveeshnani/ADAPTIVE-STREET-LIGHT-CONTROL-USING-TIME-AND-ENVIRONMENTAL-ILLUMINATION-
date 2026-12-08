/* rtc_adc_int.c : RTC + ADC + external interrupt */
#include "project.h"
 
/* ================= RTC ================= */
void Init_RTC(void)
{
CCR = 0x02;                 /* Disable RTC and reset the clock divider */
CIIR = 0;                   /* No counter increment interrupts */
 
PREINT = 456;               /* PCLK = 15 MHz: int(15000000/32768)-1 */
PREFRAC = 25024;            /* 15000000 - (456+1)*32768 */
 
SEC = 0;                    /* start 17:59:00, SUN 22/11/2026 */
MIN = 59;
HOUR = 17;
 
DOM = 22;
MONTH = 11;
YEAR = 2026;
DOW = 0;
 
CCR = 0x01;                 /* Enable RTC */
}
 
void RTC_SetTime(u32 hour, u32 minute, u32 second)
{
if(hour < 24 && minute < 60 && second < 60)
{
SEC = second;
MIN = minute;
HOUR = hour;
}
}
 
void RTC_SetDate(u32 date, u32 month, u32 year, u32 day)
{
if(date >= 1 && date <= 31 &&
   month >= 1 && month <= 12 &&
   year >= 2000 && year <= 2099 &&
   day <= 6)
{
DOM = date;
MONTH = month;
YEAR = year;
DOW = day;
}
}
 
void displaytime(void)
{
Charlcd((HOUR / 10) + 48);
Charlcd((HOUR % 10) + 48);
Charlcd(':');
Charlcd((MIN / 10) + 48);
Charlcd((MIN % 10) + 48);
Charlcd(':');
Charlcd((SEC / 10) + 48);
Charlcd((SEC % 10) + 48);
}
 
void displaydate(void)            /* prints DD/MM/YY (8 characters) */
{
u32 d, m, y;
 
d = DOM;                      /* read each RTC register once */
m = MONTH;
y = YEAR % 100;
 
Charlcd((d / 10) + 48);
Charlcd((d % 10) + 48);
Charlcd('/');
Charlcd((m / 10) + 48);       /* MONTH */
Charlcd((m % 10) + 48);
Charlcd('/');
Charlcd((y / 10) + 48);
Charlcd((y % 10) + 48);
}
 
/* Status screen (16x2 LCD, every line is exactly 16 characters):
   line 1:  HH:MM:SS DAY ON      (or OFF)
   line 2:  DD/MM/YY LNNN.NN     (DD/MM/YY = date with MONTH, NNN.NN = LDR value, 2 decimals) */
void RTC_Display(u32 ldr100, u8 lightOn)
{
Cmdlcd(GOTO_LINE1_POS0);
displaytime();
Charlcd(' ');
 
if(DOW == 0)      Strlcd("SUN");
else if(DOW == 1) Strlcd("MON");
else if(DOW == 2) Strlcd("TUE");
else if(DOW == 3) Strlcd("WED");
else if(DOW == 4) Strlcd("THU");
else if(DOW == 5) Strlcd("FRI");
else              Strlcd("SAT");
 
Charlcd(' ');
if(lightOn) Strlcd("ON ");
else        Strlcd("OFF");
 
Cmdlcd(GOTO_LINE2_POS0);
displaydate();                  /* DD/MM/YY */
Charlcd(' ');
Charlcd('L');
ldrlcd(ldr100);                 /* LDR value, e.g. 208.65 */
}
 
/* ================= ADC (LPC2129: single ADC, registers ADCR / ADDR) ================= */
void Init_ADC(void)
{
PINSEL1 &= ~(0xFF << 22);          /* P0.27 - P0.30 */
 
PINSEL1 |= AIN0_FUNC;
PINSEL1 |= AIN1_FUNC;
PINSEL1 |= AIN2_FUNC;
PINSEL1 |= AIN3_FUNC;
 
ADCR = (1 << PDN_BIT) | (CLKDIV_VAL << CLKDIV_BITS);
}
 
void Read_ADC(u8 chNO, u16 *dVal)
{
u32 d;
 
ADCR &= 0xFFFFFF00;
ADCR |= (1 << chNO);
 
ADCR &= ~(7 << ADC_CONV_START_BIT);
ADCR |= (1 << ADC_CONV_START_BIT);   /* start conversion now */
 
delay_US(3);
 
do
{
d = ADDR;                        /* single global data register */
} while(((d >> DONE_BIT) & 1) == 0);
 
ADCR &= ~(7 << ADC_CONV_START_BIT);
 
*dVal = ((d >> DIGITAL_DATA_BITS) & 1023);
}
 
/* Average of 16 conversions, returned x100 so it has 2 decimals (20865 = 208.65) */
u32 ADC_Average100(u8 chNO)
{
u32 sum = 0;
u16 v;
u8 i;
 
for(i = 0; i < 16; i++)
{
Read_ADC(chNO, &v);
sum += v;
}
 
return ((sum * 100) + 8) / 16;      /* sum/16 x100, rounded */
}
 
/* ================= EXTERNAL INTERRUPT EINT0 (P0.16) ================= */
volatile u32 menu_flag = 0;
 
void __irq EINT0_ISR(void)
{
menu_flag = 1;
EXTINT = 1;
VICVectAddr = 0;
}
 
void Init_Interrupt(void)
{
PINSEL1 &= ~(3 << 0);
PINSEL1 |=  (1 << 0);          /* P0.16 = EINT0 */
 
EXTMODE |= 1;                  /* edge sensitive */
EXTPOLAR &= ~1;                /* falling edge */
 
VICIntSelect &= ~(1 << 14);    /* IRQ, not FIQ */
 
VICVectAddr0 = (u32)EINT0_ISR;
VICVectCntl0 = (1 << 5) | 14;
 
EXTINT = 1;
 
VICIntEnable |= (1 << 14);
}

