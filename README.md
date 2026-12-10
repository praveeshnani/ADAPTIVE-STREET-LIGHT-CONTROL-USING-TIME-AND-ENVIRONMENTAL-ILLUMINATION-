# ADAPTIVE-STREET-LIGHT-CONTROL-USING-TIME-AND-ENVIRONMENTAL-ILLUMINATION #

## Objective ##
To build a street light system that works automatically using time and surrounding light.
- Turn lights ON and OFF without manual work.
- Follow an ON/OFF time set by the user.
- Detect darkness using a light sensor.
- Show the system status on an LCD.
- Save electricity and manpower.

  ## Introduction ##

Street lights switched by hand are often left ON in the daytime, which wastes power. This project solves the problem using an LPC2148 microcontroller. It checks the current time and the surrounding light, then decides whether the lights should be ON or OFF.

## Features ##
- Automatic light control
- Adjustable ON/OFF schedule, including overnight timings
- Light sensing using an LDR
- Live status on LCD
- Settings menu using a button and keypad.


  ## Components ##

| S.No | Component | Quantity | Purpose |
|:---:|---|:---:|---|
| 1 | LPC2148 ARM7 board | 1 | Controls the whole system |
| 2 | LDR sensor | 1 | Senses surrounding light |
| 3 | 16x2 LCD | 1 | Displays time and status |
| 4 | 4x4 keypad | 1 | Enters settings |
| 5 | Push button | 1 | Opens the menu |
| 6 | LEDs | 4 | Act as street lights |
| 7 | Resistors | As required | Limit current and support the LDR |
| 8 | Power supply | 1 | Powers the board |
| 9 | USB-UART cable | 1 | Loads the program |



## Software Tools ##
- **Embedded C:** programming language
- **Keil uVision:** writing and building the code
- **Proteus:** simulating the circuit
- **Flash Magic:** loading the program into the board
- **Streetlightcode/**



## Block Diagram Explanation ##
- **Inputs:** the LDR gives the light level, the keypad gives user values and the button requests the menu.
- **Controller:** the LPC2148 reads the inputs, checks the time from its built-in clock (RTC) and makes the decision.
- **Outputs:** the LCD shows the status and the LEDs turn ON or OFF.



## Circuit Connections Explanation ##
| Part | Pins | Explanation |
|---|---|---|
| LCD data | P0.8 - P0.15 | Sends characters to the LCD |
| LCD RS, RW, EN | P0.4, P0.5, P0.6 | Controls the LCD |
| Keypad rows | P1.16 - P1.19 | Used to scan the keys |
| Keypad columns | P1.20 - P1.23 | Used to detect the pressed key |
| LEDs | P1.27 - P1.30 | Street light output |
| LDR | P0.28 (AD0.1) | Analog light reading |
| Menu button | P0.16 (EINT0) | Interrupt to open the menu |


## Working #
The RTC DS1307 provides the current time to the microcontroller through I2C communication. At the same time, the LDR sensor detects the surrounding light. During daytime, the LDR detects more light, and during nighttime, it detects less light.
The LDR gives an analog voltage to the ADC of the LPC2129. The ADC converts this analog voltage into a digital value. The microcontroller reads this value and also checks the time received from the RTC.
Based on the time and light conditions, the microcontroller controls the LEDs. During daytime, the street lights remain OFF. During nighttime, the street lights automatically turn ON.
This process continues repeatedly without manual operation. The main purpose of this project is to save electricity and reduce unnecessary power consumption.



 ## Module Description ##
- **RTC module:** keeps the current time.
- **ADC module:** converts the LDR signal into a number.
- **LCD module:** displays text and values.
- **Keypad module:** reads the pressed keys.
- **Interrupt module:** detects the menu button.
- **LED module:** switches the street lights.



 ## Applications ##
Roads, highways, college campuses, parks, parking areas and residential colonies.


 ## Advantages ##
- Reduces manual work
- Helps save electricity
- Easy to use
- Low cost
- Timings can be changed without reprogramming

 ## Limitations ##
- The LDR range must be adjusted for each location.
- Shade in the daytime can turn the lights ON.
- LEDs only represent lamps; real lamps need driver or relay circuits.

## Future Scope ##
- Dimming lights late at night
- Motion detection
- IoT-based monitoring
- Solar power
