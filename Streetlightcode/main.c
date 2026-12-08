/* main.c : Adaptive Street Light Control */

#include "project.h"

 

#define LDR_ON_MIN 350 /* light ON when the LDR reading is from 350 ... */

#define LDR_ON_MAX 900 /* ... up to 900 (outside 350-900 = not dark) */

 

/* ---- Choose how the light is controlled (change this one number) ----

   1 = TIME OR LDR : ON if inside the ON..OFF schedule OR it is dark

   2 = TIME AND LDR : ON only if inside the schedule AND it is dark

   3 = TIME only : schedule decides, LDR ignored

   4 = LDR only : darkness decides, schedule ignored */

#define LIGHT_MODE 1

 

/* Returns 1 if the current RTC time is inside the ON..OFF schedule */

u8 IsNightTime(void)

{

 u32 Current_time;

 u32 ON_TIME;

 u32 OFF_TIME;

 

 Current_time = (HOUR * 60) + MIN;

 ON_TIME = (ON_HOUR * 60) + ON_MIN;

 OFF_TIME = (OFF_HOUR * 60) + OFF_MIN;

 

 if(ON_TIME < OFF_TIME)

 {

  if(Current_time >= ON_TIME && Current_time < OFF_TIME)

   return 1;

  else

   return 0;

 }

 else if(ON_TIME > OFF_TIME) /* schedule crosses midnight */

 {

  if(Current_time >= ON_TIME || Current_time < OFF_TIME)

   return 1;

  else

   return 0;

 }

 

 return 0; /* ON time == OFF time */

}

 

int main()

{

 u32 ldr100; /* LDR value x 100 (e.g. 20865 = 208.65) */

 u8 night, on;

 u8 dark = 0; /* remembers dark/bright between readings */

 u8 prev = 0; /* previous light state (0 = OFF) */

 

 Initlcd();

 Init_RTC();

 Init_ADC();

 InitKPM();

 Init_LED();

 Init_Interrupt();

 

 Cmdlcd(CLEAR_LCD);

 Strlcd("ADAPTIVE STREET");

 Cmdlcd(GOTO_LINE2_POS0);

 Strlcd("LIGHT CONTROL");

 delay_S(2);

 Cmdlcd(CLEAR_LCD);

 

 while(1)

 {

  if(menu_flag == 1) /* menu button (EINT0) pressed */

  {

   menu_flag = 0;

   Menu();

   Cmdlcd(CLEAR_LCD);

   continue;

  }

 

  ldr100 = ADC_Average100(1); /* LDR on P0.28 = channel 1 */

 

  night = IsNightTime(); /* inside ON..OFF schedule? */

  dark = (ldr100 >= (LDR_ON_MIN * 100)) && (ldr100 <= (LDR_ON_MAX * 100));

#if LIGHT_MODE == 1

  on = (night || dark);

#elif LIGHT_MODE == 2

  on = (night && dark);

#elif LIGHT_MODE == 3

  on = night;

#else

  on = dark;

#endif

 

  if(on) Streetlight_ON();

  else Streetlight_OFF();

 

  if(on != prev) /* beep when the state changes */

  {

   prev = on;

   Buzzer_Beep();

  }

 

  RTC_Display(ldr100, on); /* status screen (LDR as NNN.NN) */

 

  delay_MS(200);

 }

}

