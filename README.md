# Adaptive Street Light Control Using Time and Environmental Illumination

An embedded street-light control project built around the **LPC2148 ARM7 microcontroller**. The system uses real-time clock (RTC) information and ambient-light measurements from an LDR to control a streetlight LED.

## 1. Project Overview

Conventional streetlights may remain ON when they are not required. This project demonstrates an adaptive street-light controller that monitors the time and surrounding illumination, then controls the LED output accordingly.

The project uses an LCD to display the RTC time and status, a keypad for user input, and an external interrupt (EINT0) to enter the RTC editing routine.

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

The repository separates source code, project documentation, and visual references. The five newly added hardware/architecture images, together with the flowchart and Flash Magic reference screenshots, are stored in `Reference_images/`. The project report PDF is stored in `project overview/`.

```text
Arm_miniproject/
├── README.md
├── CODE/
│   └── (Embedded C source and header files)
├── Reference_images/
│   ├── system_flowchart.png
│   ├── flash_magic_configuration.png
│   ├── lpc2148_architecture_block_diagram.png
│   ├── system_block_diagram.png
│   ├── lcd_wiring_schematic.png
│   ├── keypad_4x4_module.png
│   └── lcd_16x2_module.png
└── project overview/
    └── Adaptive Street Light Control Using Time and Environmental Illumination.pdf

<!-- CODE directory contents are listed below. -->
<!--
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
-->```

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

![System flowchart](Reference_images/system_flowchart.png)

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


## 7. System Architecture and Hardware Reference Images

### 7.1 Overall System Block Diagram

The block diagram presents the major input, processing, and output sections of the adaptive street-light controller. The RTC supplies time information, the LDR sensor provides an analog representation of ambient illumination, and the keypad/external interrupt provide user interaction. The LPC2148 processes these inputs and drives the LCD status display and streetlight LED output.

![LPC2148 system block diagram](Reference_images/lpc2148_architecture_block_diagram.png)

### 7.2 Functional Hardware Interconnection

This second architecture view emphasizes the connection of the 4×4 keypad, EINT0 switch, LDR input, RTC, LCD, and LED to the LPC2148. It gives a quick visual overview of how the peripherals communicate with the microcontroller. Treat the labels as a functional overview; verify actual pin assignments against the circuit and source code before wiring.

![Adaptive street-light hardware block diagram](Reference_images/system_block_diagram.png)

### 7.3 LCD Interface Circuit

The schematic illustrates a 16×2 character LCD connection with a contrast-adjustment potentiometer. The potentiometer changes the LCD contrast so that displayed characters remain readable. The LCD is used by the project to present RTC information and the streetlight operating status. Confirm the LCD control/data pin mapping with the LCD driver definitions in `CODE/`.

![LCD interface wiring schematic](Reference_images/lcd_wiring_schematic.png)

### 7.4 4×4 Matrix Keypad

The 4×4 matrix keypad provides a compact user-input interface. Its row and column arrangement allows the controller to identify pressed keys using keypad scanning logic. In this project, the keypad is associated with the RTC editing menu, allowing the user to select and enter time values. The keypad driver and key definitions are maintained in `CODE/kpm2.c`, `CODE/kpm.h`, and `CODE/kpm_defines.h`.

![4x4 matrix keypad module](Reference_images/keypad_4x4_module.png)

### 7.5 16×2 LCD Module

The 16×2 LCD module is the visual output interface for the embedded controller. It can display the current RTC time, menu prompts during time editing, and the streetlight status. The LCD driver implementation and interface definitions are maintained in `CODE/lcd.c`, `CODE/lcd.h`, and `CODE/lcd_definesh.h`.

![16x2 character LCD module](Reference_images/lcd_16x2_module.png)

## 8. RTC Editing, Keypad, and Interrupt

- The keypad driver uses a 4×4 key layout.
- EINT0 is used to request entry into the RTC editing routine.
- The interrupt service routine sets a flag; the main loop checks that flag and invokes the editing routine.
- The editing menu provides options for hours, minutes, seconds, and exit.
- The supplied edit routine validates hours in the range 0–23 and minutes/seconds in the range 0–59.

The supplied EINT implementation configures P0.1 as the external interrupt input with falling-edge triggering. Confirm the board wiring before testing.

## 9. Flashing the LPC2148 Using Flash Magic

The Flash Magic configuration screenshot is shown below for reference.

![Flash Magic configuration](Reference_images/flash_magic_configuration.png)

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

## 10. LED Control Details in the Source

The existing project documentation describes `led_status()` in `ledstatus.c` as controlling an active-low LED output on **P0.0**. It describes the LED as ON when the RTC hour is greater than 17 or less than 7, or when the measured ADC voltage is greater than 1.9 V.

The main source calls ADC initialization with channel argument `1`; a source comment identifies the LDR input as AD0.0 on P0.27. Verify the ADC channel selection and physical wiring against the target board. The code description and flowchart logic differ as noted in Section 6.

## 11. Build and Programming Workflow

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

## 12. Implementation Notes

- The project source calls RTC and ADC functions such as `init_rtc()`, `rtc_lcd()`, `init_adc()`, and `adc()`. Confirm that their implementations are present in the project build; if not, add the required source files.
- The flowchart describes a night-time check followed by an LDR threshold check. Compare this with the actual Boolean condition in `ledstatus.c` before deciding the final intended behaviour.
- The abstract mentions configurable streetlight ON/OFF times and date-related settings. The supplied editing routine should be checked before claiming those features are implemented.
- A buzzer is listed in the hardware requirements, but its control routine should be confirmed in the source before describing it as an implemented feature.
- Test keypad exit and timeout behaviour on the target hardware.

These notes distinguish the intended project description from what should be verified in the current source and hardware.

## 13. Expected Outcome

After the firmware, peripheral implementations, and hardware connections are configured correctly, the project is intended to demonstrate automatic streetlight control using RTC time and ambient-light information. The LCD provides time and status information, while the keypad and EINT0 provide a user interface for RTC editing.

---
