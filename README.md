# Adaptive Street Light Control Using Time and Environmental Illumination

An embedded street-light control project built around the **LPC2148 ARM7 microcontroller**. The system uses real-time clock (RTC) information and ambient-light measurements from an LDR to control a streetlight LED.

## 1. Project Overview

Conventional streetlights may remain ON when they are not required. This project demonstrates an adaptive street-light controller that monitors the time and surrounding illumination, then controls the LED output accordingly.

The project uses an LCD to display the RTC time and status, a keypad for user input, and an external interrupt (EINT0) to enter the RTC editing routine.

## Block Diagram

![ARM mini project block diagram](Reference_images/arm_miniproject_block_diagram.svg)

## 2. Main Features

- LPC2148 ARM7 microcontroller-based control.
- RTC-based time monitoring and display.
- LDR input sampled through the ADC.
- Automatic LED control using time and ambient-light conditions.
- 16×2 LCD for displaying time and LED status.
- 4×4 matrix keypad for menu input.
- EINT0 external interrupt to enter the RTC editing menu.
- RTC hour, minute, and second editing through the keypad.

## 3. Hardware Requirements

The project abstract lists the following hardware:

- LPC2148 microcontroller board
- 16×2 LCD
- 4×4 matrix keypad
- LED / streetlight LED module
- LDR (Light Dependent Resistor)

**Implementation note:** The supplied source files show LCD, keypad, RTC-related, ADC/LDR, interrupt, and LED-control interfaces. A buzzer is listed in the abstract, but a buzzer-control routine is not visible in the supplied source files.

## 4. Software Requirements

- Embedded C
- Keil C Compiler / Keil µVision
- Flash Magic (for programming the LPC2148)
- LPC21xx device header and target support files

The source code includes `LPC21xx.h` for LPC214x register definitions.

## 5. Repository Structure

The project source files are kept inside `CODE/`. The five reference images are embedded below using GitHub-hosted image URLs. They are not stored in the repository, so the `Reference_images/` folder remains available for future images.

```text
Arm_miniproject/
├── README.md
├── Reference_images/
│   └── (reserved for future reference images)
└── CODE/
    ├── FILES
    ├── defines.h
    ├── delay.c
    ├── delay.h
    ├── edit.c
    ├── edit.h
    ├── eint.c
    ├── eint.h
    ├── funs.c
    ├── funs.h
    ├── kpm.h
    ├── kpm2.c
    ├── kpm_defines.h
    ├── lcd.c
    ├── lcd.h
    ├── lcd_definesh.h
    ├── led_status.h
    ├── ledstatus.c
    ├── ledstatus.h
    ├── maiin.c
    └── types.h
```

### Source file responsibilities

| File / module | Purpose |
|---|---|
| `maiin.c` | Main program flow and peripheral initialization calls |
| `defines.h` | Common project definitions |
| `types.h` | Type definitions used by the project |
| `delay.c`, `delay.h` | Delay function implementation and declarations |
| `edit.c`, `edit.h` | RTC editing menu logic |
| `eint.c`, `eint.h` | External interrupt configuration and service routine |
| `funs.c`, `funs.h` | Supporting project functions |
| `kpm2.c`, `kpm.h`, `kpm_defines.h` | Keypad scanning and keypad definitions |
| `lcd.c`, `lcd.h`, `lcd_definesh.h` | LCD interface and definitions |
| `ledstatus.c`, `ledstatus.h`, `led_status.h` | LED status control interface |
| `FILES` | Existing file included in the CODE directory |

The filename `maiin.c` is intentionally shown as it appears in the repository.

## 6. System Flowchart and Working

The system flowchart below illustrates the complete control sequence, including initialization, RTC display, EINT0-based RTC editing, LDR measurement, and LED control.

![System flowchart](https://github.com/user-attachments/assets/b04ff584-2a5b-41e4-b3a5-f27500049b28)

The supplied flowchart describes the following program sequence:

1. **Initialize LPC2148:** Start the microcontroller application.
2. **Initialize RTC and ADC:** Set up the real-time clock and analog-to-digital converter.
3. **Initialize LCD, keypad, Timer0, and EINT0:** Prepare the user interface, timer, and external interrupt.
4. **Read RTC time:** Obtain the current time from the RTC.
5. **Display time on LCD:** Show the current time to the user.
6. **Check EINT0:** If EINT0 is pressed, enter the RTC editing routine. After editing, return to the main sequence. If it is not pressed, continue.
7. **Read LDR ADC value:** Measure the ambient-light level through the ADC.
8. **Check the RTC time window:** The flowchart checks whether the RTC hour is between 18 and 23, or between 0 and 6.
9. **Control the LED:** If the time condition is false, the flowchart switches the LED OFF. If the time condition is true, it checks whether the LDR voltage is greater than 1.9 V. A voltage greater than 1.9 V switches the LED ON; otherwise, the LED is switched OFF.
10. **Repeat:** Continue reading the time and ambient-light level in the main loop.

### Flowchart decision logic

According to the supplied flowchart, the LED turns ON only when **both** conditions are satisfied:

- RTC hour is in the specified night-time window: 18–23 or 0–6.
- LDR voltage is greater than 1.9 V.

If either condition is not satisfied, the flowchart leads to LED OFF.

> **Important implementation check:** The existing source-code description in this README records the `led_status()` condition as an OR condition (time window OR ADC voltage above 1.9 V), whereas the supplied flowchart shows a sequential AND condition (time window AND LDR voltage above 1.9 V). Confirm the actual condition in `CODE/ledstatus.c` and decide which behaviour is intended before the final hardware demonstration.

### Hardware connection reference images

The following images are embedded in the relevant hardware sections using GitHub-hosted URLs. The image files are not stored in the repository.

## LPC2148 street-light system block diagram

This diagram gives the high-level view of the controller and its peripheral modules. The LPC2148 is the central processing unit: it receives time information from the RTC, ambient-light information from the LDR/ADC, and user commands from the keypad or external interrupt. It then updates the LCD and controls the streetlight LED. The diagram is a functional overview; use the pin definitions in the source files for exact wiring.

## LCD wiring and contrast adjustment

The LCD reference image shows the character display used by the controller. In this project, the LCD uses an 8-bit data bus on P0.8–P0.15, with RS on P0.16, RW on P0.17, and EN on P0.18. These assignments are defined in `CODE/lcd_definesh.h`. The LCD is initialized and written by `CODE/lcd.c`; it displays the RTC time, menu prompts, and LED status.

![LCD display](https://github.com/user-attachments/assets/3923ea8a-d2b1-4a97-975d-2a8ca0451be6)

## 4×4 matrix keypad

The keypad is the user-input interface used by the RTC editing menu. The firmware scans four row lines and four column lines to identify a pressed key. The project assigns rows to P1.16–P1.19 and columns to P1.20–P1.23, as defined in `CODE/kpm_defines.h`. The key layout and scanning logic are implemented in `CODE/kpm2.c`; detected numeric keys are used to enter hour, minute, or second values.

![4x4 matrix keypad component](https://github.com/user-attachments/assets/a65724ef-62ce-4351-bd86-6d457463da5e)

## 16×2 LCD module

The 16×2 LCD is the system’s visual output device. It presents the current RTC time and the LED state, and provides prompts while the user edits the RTC through the keypad. The LCD interface is connected to LPC2148 GPIO pins according to the definitions in `CODE/lcd_definesh.h`.

![16x2 LCD display](https://github.com/user-attachments/assets/3923ea8a-d2b1-4a97-975d-2a8ca0451be6)

## Complete controller and peripheral block diagram

This reference image relates to the LDR and RTC editing hardware. The controller receives ambient-light information from the LDR and time information from the RTC. The RTC provides hour/minute data; the LDR supplies an analog light-level signal to the ADC; the keypad and EINT0 switch provide user interaction. The microcontroller executes the time-and-light decision logic, sends time/status information to the LCD, and drives the LED output. The power supply must provide the voltage levels required by the controller and peripheral modules.

## 7. RTC Editing, Keypad, and Interrupt

![LDR and RTC editing reference](https://github.com/user-attachments/assets/3c23ac13-b98f-4504-9c77-ed925ef96aa0)

- The keypad driver uses a 4×4 key layout.
- EINT0 is used to request entry into the RTC editing routine.
- The interrupt service routine sets a flag; the main loop checks that flag and invokes the editing routine.
- The editing menu provides options for hours, minutes, seconds, and exit.
- The supplied edit routine validates hours in the range 0–23 and minutes/seconds in the range 0–59.

The system supports RTC editing using the external interrupt and keypad.

1. Press the button connected to EINT0.
2. The external interrupt service routine sets a flag.
3. The main program detects the flag and opens the RTC editing menu.
4. Use the keypad to select the value to edit:
   - `1` – Edit hours
   - `2` – Edit minutes
   - `3` – Edit seconds
   - `4` – Exit
5. Enter the required value using the keypad.
6. The program validates the entered value before updating the RTC register.

Valid ranges:

| RTC Field | Valid Range |
|---|---|
| Hours | 0–23 |
| Minutes | 0–59 |
| Seconds | 0–59 |

The keypad uses Timer0 to implement a key-entry timeout.

The supplied EINT implementation configures P0.1 as the external interrupt input with falling-edge triggering. Confirm the board wiring before testing.

## 8. Flashing the LPC2148 Using Flash Magic

The Flash Magic configuration screenshot is shown below for reference.

![Flash Magic configuration](https://github.com/user-attachments/assets/7d9d0962-bd10-4a24-b3e8-f723aa49aaab)

The supplied Flash Magic screenshot shows the configuration used to prepare and program the LPC2148.

### Step 1 – Communications

The screenshot shows these communication settings:

| Setting | Value shown |
|---|---|
| COM Port | COM1 |
| Baud Rate | 7200 |
| Device | LPC2148 |
| Interface | None (ISP) |
| Oscillator Frequency | 12.000000 MHz |

Select the COM port assigned to your board. The COM port and baud rate may differ on another computer or board setup.

### Step 2 – Erase

The erase panel shows the flash block list, with block 5 selected in the list. The **Erase all Flash + Code Rd Prot** option is checked, while **Erase blocks used by Hex File** is unchecked.

**Caution:** Erasing all flash removes the existing contents of the device. Confirm that this is intended before starting the operation.

### Step 3 – Select the HEX file

The screenshot shows a HEX file selected for programming:

`smart_lab_guardian.hex`

Browse to the HEX file generated by your Keil project. The file name and location must match the firmware you intend to program; do not select an unrelated HEX file.

### Step 4 – Programming options

The screenshot shows:

- **Verify after programming:** Enabled
- **Set Code Read Prot:** Disabled
- **Fill unused Flash:** Disabled
- **Gen block checksums:** Disabled / unavailable in the shown configuration
- **Execute:** Disabled / unavailable in the shown configuration

Verification checks the programmed contents after the programming operation.

### Step 5 – Start

After checking the device, communication settings, erase selection, HEX file, and options, click **Start** to begin programming. Wait for Flash Magic to report the operation result before resetting or disconnecting the board.

## 9. LED Control Details in the Source

The existing project documentation describes `led_status()` in `ledstatus.c` as controlling an active-low LED output on **P0.0**. It describes the LED as ON when the RTC hour is greater than 17 or less than 7, or when the measured ADC voltage is greater than 1.9 V.

The main source calls ADC initialization with channel argument `1`; a source comment identifies the LDR input as AD0.0 on P0.27. Verify the ADC channel selection and physical wiring against the target board. The code description and flowchart logic differ as noted in Section 6.

## 10. Build and Programming Workflow

1. Open Keil µVision and create or configure an LPC2148 / ARM7 project.
2. Add the required source files from `CODE/` to the project.
3. Add the required startup code and LPC21xx device support files for the target.
4. Check that all called peripheral functions have their implementations included.
5. Configure the target clock, memory, and linker settings for the actual LPC2148 board.
6. Build the project and resolve compiler or linker errors.
7. Generate the HEX output file.
8. Open Flash Magic and configure the communication and device settings.
9. Select the correct HEX file and program the microcontroller.
10. Verify RTC, LCD, keypad, EINT0, ADC/LDR, and LED operation on the hardware.

Pin assignments, oscillator settings, and peripheral configuration must match the actual circuit and board.

## 11. Implementation Notes

- The project source calls RTC and ADC functions such as `init_rtc()`, `rtc_lcd()`, `init_adc()`, and `adc()`. Confirm that their implementations are present in the project build; if not, add the required source files.
- The flowchart describes a night-time check followed by an LDR threshold check. Compare this with the actual Boolean condition in `ledstatus.c` before deciding the final intended behaviour.
- The abstract mentions configurable streetlight ON/OFF times and date-related settings. The supplied editing routine should be checked before claiming those features are implemented.
- A buzzer is listed in the hardware requirements, but its control routine should be confirmed in the source before describing it as an implemented feature.
- Test keypad exit and timeout behaviour on the target hardware.

These notes distinguish the intended project description from what should be verified in the current source and hardware.

---
## 12. Important Implementation Details
This section describes what the uploaded source code currently implements.

## ADC Configuration
The main program calls:

Init_adc(1);
This selects ADC0 channel 1.

The ADC input is configured on P0.28 / AD0.1.

The ADC uses software-controlled conversion. The program starts a conversion, waits for the DONE bit, reads the 10-bit result, and converts it into voltage.

## ADC Reading Frequency
The main loop repeatedly calls:

led_status();
Inside this function, the program calls:

float adc_val = adc();
Therefore, the LDR is sampled repeatedly as the main loop runs. The source code does not configure a fixed periodic ADC sampling interval.

## RTC Configuration
The RTC is configured to use the external 32.768 kHz crystal.

The RTC is enabled using the Clock Control Register.

## LED Control
The streetlight output uses P0.0 and is active-low.

The LED is ON when the RTC hour is within the permitted period and the LDR voltage is greater than 1.9 V.

## External Interrupt
EINT0 is configured on P0.1.

The interrupt service routine sets the flag variable. The main loop checks this flag and enters the RTC editing function.

## Timer0
Timer0 is used by the keypad scanning code to limit the wait for a key press. The current keypad code starts a 10-second timer while waiting for input.

## RTC Editing
The keypad menu allows editing of the RTC hour, minute, and second registers.

The current source code does not provide a separate keypad menu for changing the streetlight operating hours. The operating period is currently fixed in led_status.c.

## Features Not Yet Implemented in the Uploaded Source
The following should not be considered implemented features unless additional code is added:

Automatic seasonal sunrise and sunset calculation.
A separate user-configurable streetlight schedule.
A buzzer control routine.
A wireless monitoring or mobile application interface.
Hardware burst-mode ADC sampling.
The system currently adapts to illumination changes through the LDR within its fixed RTC operating period.

## 12. Troubleshooting

| **Problem**                     | **Possible Cause**                                              | **Suggested Check**                                            |
| ------------------------------- | --------------------------------------------------------------- | -------------------------------------------------------------- |
| LCD is blank                    | Incorrect connections or initialization                         | Check LCD power, contrast, RS, RW, EN, and data pins           |
| RTC time is not updating        | Crystal or RTC configuration issue                              | Check the 32.768 kHz crystal and RTC clock configuration       |
| RTC time resets after power OFF | Backup supply not connected or not working                      | Check the RTC backup battery and VBAT connection               |
| ADC value is not changing       | Incorrect ADC pin or LDR wiring                                 | Verify P0.28 / AD0.1 against `Init_adc(1)`                     |
| LED is always OFF               | RTC condition or LDR threshold not satisfied                    | Check the displayed time and ADC voltage                       |
| LED is always ON                | ADC voltage remains above threshold during the permitted period | Check the LDR voltage-divider circuit and threshold            |
| Keypad is not responding        | Incorrect row or column wiring                                  | Verify P1.16–P1.23 connections                                 |
| RTC edit button is not working  | Incorrect EINT0 wiring or configuration                         | Check the button connection to P0.1                            |
| Keypad input times out          | No key press detected within the configured time                | Check keypad connections and Timer0 operation                  |
| Programming fails               | Incorrect COM port or boot configuration                        | Check the UART connection, boot mode, and Flash Magic settings |

## 12. Expected Outcome

After the firmware, peripheral implementations, and hardware connections are configured correctly, the project is intended to demonstrate automatic streetlight control using RTC time and ambient-light information. The LCD provides time and status information, while the keypad and EINT0 provide a user interface for RTC editing.

## Author and Contributions

**Vasu Gajivelli**

Embedded Systems | ARM7 | Embedded C | Microcontrollers | IoT

- LinkedIn: [linkedin.com/in/vasu-gajivelli-1a8860321](https://linkedin.com/in/vasu-gajivelli-1a8860321)
