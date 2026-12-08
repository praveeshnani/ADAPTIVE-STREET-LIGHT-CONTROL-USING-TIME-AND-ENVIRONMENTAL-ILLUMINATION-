/* project.h - shared header for the Adaptive Street Light project (LPC2129)
   Contains: types, bit macros, clock, LCD/keypad/ADC defines and all prototypes.
   Keep this file in the SAME folder as the .c files. */
#ifndef PROJECT_H
#define PROJECT_H

#include <LPC21xx.h>

/* ---------------- types ---------------- */
typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;
typedef signed char    s8;
typedef signed int     s32;
typedef float          f32;

/* ---------------- bit macros ---------------- */
#define SETBIT(WORD,BITPOS)      ((WORD) |=  (1U << (BITPOS)))
#define CLRBIT(WORD,BITPOS)      ((WORD) &= ~(1U << (BITPOS)))
#define CPLBIT(WORD,BITPOS)      ((WORD) ^=  (1U << (BITPOS)))
#define READBIT(WORD,BITPOS)     (((WORD) >> (BITPOS)) & 1U)
#define WRITEBYTE(WORD,STARTBITPOS,VAL) \
        ((WORD) = ((WORD) & ~(0xFFU << (STARTBITPOS))) | ((u32)(VAL) << (STARTBITPOS)))

/* ---------------- ADC register fallback (LPC2129 has one ADC: ADCR / ADDR) ---------------- */
#ifndef ADCR
#define ADCR (*((volatile unsigned long *)0xE0034000))
#endif
#ifndef ADDR
#define ADDR (*((volatile unsigned long *)0xE0034004))
#endif

/* ---------------- clock (12 MHz crystal, PLL x5 set in Startup.s) ---------------- */
#define FOSC                12000000
#define CCLK                (FOSC*5)
#define PCLK                (CCLK/4)
#define ADC_CLK             3000000

/* ---------------- ADC defines ---------------- */
#define PDN_BIT             21
#define CLKDIV_BITS         8
#define CLKDIV_VAL          4
#define ADC_CONV_START_BIT  24
#define DONE_BIT            31
#define DIGITAL_DATA_BITS   6
#define AIN0_FUNC           0x00400000
#define AIN1_FUNC           0x01000000
#define AIN2_FUNC           0x04000000
#define AIN3_FUNC           0x10000000

/* ---------------- LCD defines ---------------- */
#define CLEAR_LCD          0x01
#define RET_CUR_HOME       0x02
#define SHIFT_CUR_RIGHT    0x06
#define SHIFT_CUR_LEFT     0x07
#define DSP_OFF            0x08
#define DSP_ON_CUR_OFF     0x0C
#define DSP_ON_CUR_ON      0x0E
#define DSP_ON_CUR_BLK     0x0F
#define SHIFT_DSP_LEFT     0x10
#define SHIFT_DSP_RIGHT    0x14
#define MODE_8BIT_1LINE    0x30
#define MODE_4BIT_1LINE    0x20
#define MODE_8BIT_2LINE    0x38
#define MODE_4BIT_2LINE    0x28
#define GOTO_LINE1_POS0    0x80
#define GOTO_LINE2_POS0    0xC0
#define GOTO_LINE3_POS0    0x94
#define GOTO_LINE4_POS0    0xD4
#define GOTO_CGRAM_START   0x40
#define LCD_DATA           8     /* D0-D7 on P0.8-P0.15 */
#define LCD_RS             4     /* P0.4 */
#define LCD_RW             5     /* P0.5 */
#define LCD_EN             6     /* P0.6 */
#define LCD_MODE           8

/* ---------------- keypad pins (Port 1) ---------------- */
#define ROW0 16
#define ROW1 17
#define ROW2 18
#define ROW3 19
#define COL0 20
#define COL1 21
#define COL2 22
#define COL3 23

/* ---------------- keypad type ----------------
   1 = Proteus calculator keypad  (7 8 9 / , 4 5 6 X , 1 2 3 - , C 0 = +)   OK key = '='  CLEAR key = 'C'
   0 = real 4x4 membrane keypad   (1 2 3 A , 4 5 6 B , 7 8 9 C , * 0 # D)   OK key = '#'  CLEAR key = '*' */
#define PROTEUS_KEYPAD 1

#if PROTEUS_KEYPAD
#define KEY_OK   '='
#define KEY_CLR  'C'
#define OK_TXT   "=OK"
#else
#define KEY_OK   '#'
#define KEY_CLR  '*'
#define OK_TXT   "#=OK"
#endif

/* ---------------- LED / buzzer pins ---------------- */
#define LED    27     /* P1.27 - P1.30 */
#define BUZZER 25     /* P0.25 */

/* ---------------- shared variables ---------------- */
extern volatile u32 menu_flag;
extern u32 ON_HOUR, ON_MIN, OFF_HOUR, OFF_MIN;

/* ---------------- delay ---------------- */
void delay_US(u32 dlyUS);
void delay_MS(u32 dlyMS);
void delay_S(u32 dlyS);

/* ---------------- LCD ---------------- */
void Writelcd(u8 dat);
void Cmdlcd(u8 cmd);
void Charlcd(u8 asciival);
void Initlcd(void);
void Strlcd(s8 *);
void u32lcd(u32 n);
void u32lcdN(u32 n, u8 digits);   /* zero padded, e.g. 0049 */
void ldrlcd(u32 v100);            /* prints value x100 as NNN.NN, e.g. 20865 -> 208.65 */

/* ---------------- keypad ---------------- */
void InitKPM(void);
u8   ColScan(void);
u8   RowCheck(void);
u8   ColCheck(void);
u8   KeyScan(void);
u8   GetKey(void);               /* waits for press, debounces, waits for release */

/* ---------------- RTC ---------------- */
void Init_RTC(void);
void RTC_Display(u32 ldr100, u8 lightOn);  /* status screen, LDR shown as NNN.NN */
void displaytime(void);
void displaydate(void);           /* prints DD/MM */
void RTC_SetTime(u32 hour, u32 minute, u32 second);
void RTC_SetDate(u32 date, u32 month, u32 year, u32 day);

/* ---------------- ADC ---------------- */
void Init_ADC(void);
void Read_ADC(u8 chNO, u16 *dVal);          /* one conversion, 0..1023 */
u32  ADC_Average100(u8 chNO);               /* average of 16 conversions, x100 (e.g. 20865 = 208.65) */

/* ---------------- interrupt ---------------- */
void Init_Interrupt(void);

/* ---------------- LED / buzzer ---------------- */
void Init_LED(void);
void Streetlight_ON(void);
void Streetlight_OFF(void);
void Buzzer_Beep(void);

/* ---------------- menu ---------------- */
void Menu(void);

#endif

