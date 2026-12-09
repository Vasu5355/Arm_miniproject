# Adaptive Street Light Control Using Time and Environmental Illumination

An embedded street-light control project built around the **LPC2148 ARM7 microcontroller**. The system combines RTC-based time monitoring with an LDR-based ambient-light measurement to control an LED streetlight automatically.

## Project Overview

Conventional streetlights that rely only on fixed schedules or manual switching can remain ON when they are not needed. This project demonstrates an adaptive approach: the controller checks the time and the surrounding illumination, then updates the streetlight output.

The project abstract describes a user-configurable ON/OFF schedule and an interrupt-driven menu. The supplied source code currently implements RTC display/editing and an LDR/time-based LED decision; see [Implementation notes](#implementation-notes) for differences and missing source files.

## Main Features

- LPC2148-based embedded control.
- RTC-based time display.
- LDR input sampled through the microcontroller ADC.
- Automatic LED control based on time and ambient illumination.
- 16×2 LCD status display.
- 4×4 matrix keypad input.
- External interrupt (EINT0) used to enter the RTC editing menu.
- Keypad menu for editing hours, minutes, and seconds.

## Hardware Requirements

The project abstract lists the following hardware:

- LPC2148 microcontroller
- LCD
- 4×4 matrix keypad
- LEDs / streetlight LED module
- LDR (Light Dependent Resistor)
- Buzzer

**Note:** The supplied C files directly configure and use the LPC2148, LCD, keypad, LDR/ADC interface, RTC-related functions, and an LED output. A buzzer is listed in the abstract, but no buzzer-control implementation is present in the supplied source archive.

## Software Requirements

As specified in the project abstract:

- Embedded C
- Keil C Compiler / Keil µVision
- Flash Magic (for programming the target board)

The source includes the LPC21xx device header (`LPC21xx.h`) and a Keil ARM startup assembly file (`Startup.s`).

## Repository Structure

The supplied ZIP contains the following files:

```text
Arm_miniproject-main/
├── CODE/
│   └── FILES
├── Startup.s
├── defines.h
├── delay.c
├── delay.h
├── edit.c
├── edit.h
├── eint.c
├── eint.h
├── funs.h
├── kpm.h
├── kpm2.c
├── kpm_defines.h
├── lcd.c
├── lcd.h
├── lcd_defines.h
├── ledstatus.c
├── ledstatus.h
├── maiin.c
└── types.h
```

`maiin.c` contains the `main()` function (the filename is spelled with three consecutive `i` characters in the supplied archive).

## System Operation

1. The program initializes the LCD, external interrupt, RTC, keypad, and ADC.
2. The RTC time is displayed on the LCD.
3. The main loop checks whether the EINT0 interrupt has requested the edit menu.
4. When the menu is entered, keypad input is used to select and edit the hour, minute, or second value.
5. The LDR voltage is read through the ADC.
6. The LED output is updated according to the time and illumination condition.
7. The LCD displays the LED status as `LED:ON` or `LED:OFF`.

### LED Control Logic in the Supplied Code

The `led_status()` function in `ledstatus.c` switches the active-low LED ON when either condition is true:

- The RTC hour is greater than 17 (after 5 PM), or less than 7 (before 7 AM); **or**
- The measured ADC voltage is greater than 1.9 V.

Otherwise, the LED is switched OFF.

The LED output is connected in the code to **P0.0**. The LDR ADC setup is called with channel argument `1` in `maiin.c`; the comment in that file identifies the LDR input as AD0.0 on P0.27. Verify the actual board wiring and ADC channel configuration before testing.

## Keypad and Interrupt Interface

- The keypad driver uses a 4×4 lookup table.
- The EINT0 setup configures **P0.1** as the external interrupt input, with falling-edge triggering.
- The interrupt service routine sets a flag. The main loop checks this flag and calls the RTC edit routine.
- The edit menu provides options for hours, minutes, seconds, and exit.
- The supplied edit routine validates hours in the range 0–23 and minutes/seconds in the range 0–59.

## Implementation Notes

The README is based on the uploaded project abstract and the contents of the supplied ZIP archive. The following points are important when building or extending the project:

1. **RTC and ADC implementation files are not included in the ZIP.** The code declares or calls `init_rtc()`, `rtc_lcd()`, `init_adc()`, and `adc()`, but their function definitions are not present in the supplied C files. The project will need the corresponding implementation files (or equivalent function definitions) before it can be expected to build and link successfully.
2. The abstract describes configurable streetlight ON Time and OFF Time. The supplied `edit.c` implementation edits only the RTC hour, minute, and second fields; it does not implement separate user-configurable streetlight ON/OFF schedule values.
3. The abstract mentions editing date/day/month/year. Those editing functions are not present in the supplied `edit.c` file.
4. The abstract lists a buzzer, but the supplied source archive does not contain a visible buzzer-control routine.
5. Check the keypad timeout and exit handling in `kpm2.c` and `edit.c` during testing. The menu's displayed exit option and the current timeout/exit handling should be verified on the target hardware.

These are observations about the uploaded files, not claims that the missing features cannot exist in another version of the project.

## Build and Flashing

The supplied archive does not include a Keil project/workspace file or a complete set of source implementations, so a fully verified build procedure cannot be provided from these files alone.

General workflow:

1. Open Keil µVision and create or configure an LPC2148/ARM7 project.
2. Add the supplied C source files and `Startup.s` to the project.
3. Ensure the LPC21xx device support/header files are available to the compiler.
4. Add the missing RTC and ADC function implementations.
5. Configure the target clock, memory, and linker settings for the actual LPC2148 board.
6. Build the project and resolve any compiler/linker errors.
7. Use Flash Magic to program the generated firmware onto the board.
8. Verify LCD, keypad, interrupt, RTC, ADC/LDR, and LED operation on the hardware.

Pin assignments and peripheral configuration must match the actual circuit. Do not assume the software comments alone are a complete wiring specification.

## Expected Outcome

When the required peripheral implementations and hardware connections are in place, the system is intended to demonstrate automatic streetlight control using time information and ambient illumination. The LCD provides a basic interface for monitoring time and LED status, while the keypad and external interrupt provide a way to edit RTC time.

## Project Reference

The project abstract is titled **“Adaptive Street Light Control Using Time and Environmental Illumination.”** It describes the objective, block diagram, hardware/software requirements, and intended workflow.

---

*README prepared from the project abstract and source archive provided with this repository.*
