/* menu_led.c : LEDs + buzzer + keypad menu (screens as in the demo video) */
#include "project.h"
 
/* ================= LED / BUZZER ================= */
void Init_LED(void)
{
IODIR1 |= (0x0F << LED);      /* P1.27 - P1.30 outputs for LEDs */
IODIR0 |= (1 << BUZZER);      /* P0.25 output for buzzer */
 
IOSET1 = (0x0F << LED);
IOCLR0 = (1 << BUZZER);
}
 
void Streetlight_ON(void)
{
IOCLR1 = (0x0F << LED);
}
 
void Streetlight_OFF(void)
{
IOSET1 = (0x0F << LED);
}
 
void Buzzer_Beep(void)
{
IOSET0 = (1 << BUZZER);
delay_MS(100);
IOCLR0 = (1 << BUZZER);
}
 
/* ================= SCHEDULE (changed from menu option 3) ================= */
u32 ON_HOUR = 18;
u32 ON_MIN = 0;
u32 OFF_HOUR = 6;
u32 OFF_MIN = 0;
 
/* ================= MENU HELPERS ================= */
 
/* Reads a number on LCD line 2 starting at column 'col'.
   maxDig : 1 or 2 digits        lo..hi : allowed range
   needOK : 0 = field ends by itself when all digits are typed (or OK key after 1 digit)
            1 = OK key must be pressed to finish (last field of a screen)
   CLEAR key clears the field. A value out of range gives a beep and asks again. */
static u32 EditField(u8 col, u8 maxDig, u32 lo, u32 hi, u8 needOK)
{
u8 buf[3];
u32 val;
u8 n, k, i;
 
while(1)
{
val = 0;
n = 0;
for(i = 0; i < maxDig; i++) buf[i] = '_';
buf[maxDig] = 0;
Cmdlcd(GOTO_LINE2_POS0 + col);
Strlcd((s8 *)buf);
 
while(1)
{
k = GetKey();
 
if(k >= '0' && k <= '9' && n < maxDig)
{
val = (val * 10) + (k - '0');
buf[n++] = k;
Cmdlcd(GOTO_LINE2_POS0 + col);
Strlcd((s8 *)buf);
if(n == maxDig && needOK == 0) break;
}
else if(k == KEY_CLR)                  /* clear this field */
{
val = 0;
n = 0;
for(i = 0; i < maxDig; i++) buf[i] = '_';
Cmdlcd(GOTO_LINE2_POS0 + col);
Strlcd((s8 *)buf);
}
else if(k == KEY_OK && n > 0)          /* OK */
{
break;
}
}
 
if(val >= lo && val <= hi) return val;
Buzzer_Beep();                             /* invalid value: enter again */
}
}
 
static u32 DaysInMonth(u32 m, u32 y)
{
if(m == 2) return (y % 4 == 0) ? 29 : 28;
if(m == 4 || m == 6 || m == 9 || m == 11) return 30;
return 31;
}
 
static void Done(s8 *msg)
{
Cmdlcd(CLEAR_LCD);
Strlcd(msg);
delay_S(1);
}
 
/* ---------- 1. SET TIME ---------- */
static void SetTimeScreen(void)
{
u32 h, m;
 
Cmdlcd(CLEAR_LCD);
Strlcd("SET TIME (HH:MM)");
Cmdlcd(GOTO_LINE2_POS0);
Strlcd("HH:   MM:   " OK_TXT);
 
h = EditField(3, 2, 0, 23, 0);
m = EditField(9, 2, 0, 59, 1);
 
RTC_SetTime(h, m, 0);
Done("TIME UPDATED");
}
 
/* ---------- 2. SET DATE + DAY ---------- */
static void SetDateScreen(void)
{
u32 d, m, y, w;
 
while(1)
{
Cmdlcd(CLEAR_LCD);
Strlcd("DATE DD/MM/YY");
Cmdlcd(GOTO_LINE2_POS0);
Strlcd("D:   M:   Y:");
 
d = EditField(2, 2, 1, 31, 0);
m = EditField(7, 2, 1, 12, 0);
y = EditField(12, 2, 0, 99, 1) + 2000;
 
if(d <= DaysInMonth(m, y)) break;          /* e.g. 31/04 is rejected */
 
Buzzer_Beep();
Done("INVALID DATE");
}
 
Cmdlcd(CLEAR_LCD);
Strlcd("0:SUN..6:SAT");
Cmdlcd(GOTO_LINE2_POS0);
Strlcd("DAY(0-6):  " OK_TXT);
 
w = EditField(9, 1, 0, 6, 1);
 
RTC_SetDate(d, m, y, w);
Done("DATE UPDATED");
}
 
/* ---------- 3. LIGHT ON / OFF TIME ---------- */
static void SetLightTimeScreen(void)
{
Cmdlcd(CLEAR_LCD);
Strlcd("L_ON TIME HH:MM");
Cmdlcd(GOTO_LINE2_POS0);
Strlcd("HH:   MM:   " OK_TXT);
ON_HOUR = EditField(3, 2, 0, 23, 0);
ON_MIN  = EditField(9, 2, 0, 59, 1);
 
Cmdlcd(CLEAR_LCD);
Strlcd("L_OFF TIME HH:MM");
Cmdlcd(GOTO_LINE2_POS0);
Strlcd("HH:   MM:   " OK_TXT);
OFF_HOUR = EditField(3, 2, 0, 23, 0);
OFF_MIN  = EditField(9, 2, 0, 59, 1);
 
Done("SCHEDULE UPDATED");
}
 
/* ================= MAIN MENU ================= */
void Menu(void)
{
u8 k;
 
while(1)
{
Cmdlcd(CLEAR_LCD);
Strlcd("1.TIME  2.DATE");
Cmdlcd(GOTO_LINE2_POS0);
Strlcd("3.L_TIME 4.EXIT");
 
k = GetKey();
 
if(k == '1')      SetTimeScreen();
else if(k == '2') SetDateScreen();
else if(k == '3') SetLightTimeScreen();
else if(k == '4') break;
}
 
menu_flag = 0;            /* ignore button bounces that happened inside the menu */
}

