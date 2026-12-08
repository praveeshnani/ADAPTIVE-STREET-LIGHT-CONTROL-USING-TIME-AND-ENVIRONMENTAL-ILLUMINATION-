/* lcd_kpm.c : delay + LCD + keypad */
#include "project.h"
 
/* ================= DELAY ================= */
void delay_US(u32 dlyUS)
{
for(dlyUS*=12; dlyUS>0; dlyUS--);
}
 
void delay_MS(u32 dlyMS)
{
for(dlyMS*=12000; dlyMS>0; dlyMS--);
}
 
void delay_S(u32 dlyS)
{
for(dlyS*=12000000; dlyS>0; dlyS--);
}
 
/* ================= LCD (8-bit mode) ================= */
void Writelcd(u8 dat)
{
WRITEBYTE(IOPIN0, LCD_DATA, dat);   /* Sends 8-bit data to LCD data pins */
IOCLR0 = (1 << LCD_RW);             /* RW low = write */
IOSET0 = (1 << LCD_EN);             /* Enable high */
delay_US(10);                       /* real LCD needs EN pulse > 450 ns */
IOCLR0 = (1 << LCD_EN);             /* Enable low completes transfer */
delay_MS(2);
}
 
void Cmdlcd(u8 cmd)
{
IOCLR0 = 1 << LCD_RS;               /* RS low = command */
Writelcd(cmd);
}
 
void Charlcd(u8 asciival)
{
IOSET0 = 1 << LCD_RS;               /* RS high = data */
Writelcd(asciival);
}
 
void Initlcd(void)
{
IODIR0 |= ((0xFF << LCD_DATA) |
           (1 << LCD_RS) |
           (1 << LCD_RW) |
           (1 << LCD_EN));          /* 8 data pins, RS, RW, EN as outputs */
 
delay_MS(50);                       /* long power-up wait (also helps Proteus) */
Cmdlcd(0x30);
delay_MS(10);
Cmdlcd(0x30);
delay_MS(5);
Cmdlcd(0x30);
delay_MS(5);
 
Cmdlcd(MODE_8BIT_2LINE);            /* 2-line mode, needed for line 2 */
delay_MS(5);
Cmdlcd(MODE_8BIT_2LINE);            /* send again to be sure */
delay_MS(5);
Cmdlcd(DSP_ON_CUR_OFF);
delay_MS(5);
Cmdlcd(CLEAR_LCD);
delay_MS(10);                       /* clear needs > 1.6 ms */
Cmdlcd(SHIFT_CUR_RIGHT);
delay_MS(5);
}
 
void Strlcd(s8 *s)
{
while(*s)
{
Charlcd(*s++);
}
}
 
void u32lcd(u32 n)
{
u8 a[10];
s32 i = 0;
 
if(n == 0)
{
Charlcd('0');
}
else
{
while(n > 0)
{
a[i] = (n % 10) + 48;
n /= 10;
i++;
}
for(--i; i >= 0; i--)
{
Charlcd(a[i]);
}
}
}
 
/* Prints n using exactly 'digits' digits, padded with zeros (e.g. 0049) */
void u32lcdN(u32 n, u8 digits)
{
u8 a[10];
s32 i;
 
for(i = digits - 1; i >= 0; i--)
{
a[i] = (n % 10) + 48;
n /= 10;
}
for(i = 0; i < digits; i++)
{
Charlcd(a[i]);
}
}
 
/* Prints a value that is stored x100 as NNN.NN : 3 digits, point, 2 decimals
   (20865 -> 208.65, 4906 -> 049.06). Integer maths only; shows at most 999.99 */
void ldrlcd(u32 v100)
{
if(v100 > 99999) v100 = 99999;      /* keep it to 3 digits */
 
u32lcdN(v100 / 100, 3);             /* 3 digits before the point */
Charlcd('.');
u32lcdN(v100 % 100, 2);             /* 2 digits after the point  */
}
 
/* ================= KEYPAD (4x4 on Port 1) ================= */
/* 4x4 membrane keypad, exactly as printed on the keypad:
        1 2 3 A
        4 5 6 B
        7 8 9 C
        * 0 # D
   In the menu:  '*' = CLEAR field,  '#' = OK / ENTER  */
   #if PROTEUS_KEYPAD
    u8 kpmLUT[4][4]=            /* real membrane keypad */
{
{'1','2','3','A'},
{'4','5','6','B'},
{'7','8','9','C'},
{'*','0','=','D'}
};

#else
u8 kpmLUT[4][4]=            /* hardware  calculator keypad */
{
{'7','8','9','/'},
{'4','5','6','X'},
{'1','2','3','-'},
{'C','0','#','+'}
};
#endif

 
void InitKPM(void)
{
SETBIT(IODIR1,ROW0);
SETBIT(IODIR1,ROW1);
SETBIT(IODIR1,ROW2);
SETBIT(IODIR1,ROW3);
/* column pins stay inputs (HIGH through pull-ups) */
}
 
u8 ColScan(void)
{
u8 t;
t = READBIT(IOPIN1,COL0) &
    READBIT(IOPIN1,COL1) &
    READBIT(IOPIN1,COL2) &
    READBIT(IOPIN1,COL3);
return t;
}
 
u8 RowCheck(void)
{
u8 r = 0;
 
IOCLR1 = (1 << ROW0);
IOSET1 = (1 << ROW1);
IOSET1 = (1 << ROW2);
IOSET1 = (1 << ROW3);
if(ColScan() == 0) { r = 0; goto last; }
 
IOSET1 = (1 << ROW0);
IOCLR1 = (1 << ROW1);
IOSET1 = (1 << ROW2);
IOSET1 = (1 << ROW3);
if(ColScan() == 0) { r = 1; goto last; }
 
IOSET1 = (1 << ROW0);
IOSET1 = (1 << ROW1);
IOCLR1 = (1 << ROW2);
IOSET1 = (1 << ROW3);
if(ColScan() == 0) { r = 2; goto last; }
 
IOSET1 = (1 << ROW0);
IOSET1 = (1 << ROW1);
IOSET1 = (1 << ROW2);
IOCLR1 = (1 << ROW3);
if(ColScan() == 0) { r = 3; }
 
last:
IOCLR1 = (1 << ROW0);
IOCLR1 = (1 << ROW1);
IOCLR1 = (1 << ROW2);
IOCLR1 = (1 << ROW3);
return r;
}
 
u8 ColCheck(void)
{
u8 c = 0;
 
if(READBIT(IOPIN1,COL0)==0)       c=0;
else if(READBIT(IOPIN1,COL1)==0)  c=1;
else if(READBIT(IOPIN1,COL2)==0)  c=2;
else if(READBIT(IOPIN1,COL3)==0)  c=3;
 
return c;
}
 
u8 KeyScan(void)
{
u8 r,c,keyV;
 
while(ColScan());          /* wait for a key press */
r = RowCheck();
c = ColCheck();
keyV = kpmLUT[r][c];
 
return keyV;
}
 
/* Waits for a key, debounces it, waits until it is released */
u8 GetKey(void)
{
u8 k;
 
k = KeyScan();
delay_MS(20);
while(ColScan()==0);       /* wait for key release */
delay_MS(20);
 
return k;
}

