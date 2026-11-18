# E-Ink Display Frame – Hardware
Custom ESP32-S3 based hardware platform for a battery-powered E-Ink display frame.

This document describes the hardware, electrical connections, power architecture,
interfaces and major components of the PCB.

> **Scope:** This README documents the hardware only. Software, firmware,
> communication protocols and image-processing pipelines are not covered here.

![3D-Picture of PCB](https://github.com/eInkSolutions/Hardware/blob/main/Images/E-Ink_Bilderrahmen3D.png)

---

## Table of Contents

- [Overview](#overview)
- [Main Components](#main-components)
- [Block Diagram](#block-diagram)
- [Power Architecture](#power-architecture)
- [Main Controller](#main-controller)
- [E-Ink Displays](#e-ink-displays)
- [MicroSD Card](#microsd-card)
- [Battery and Charging](#battery-and-charging)
- [Motion Sensor](#motion-sensor)
- [USB-C](#usb-c)
- [Status LEDs](#status-leds)
- [Buttons and Switches](#buttons-and-switches)
- [Expansion Interfaces](#expansion-interfaces)
- [GPIO Assignment](#gpio-assignment)
- [PCB Design](#pcb-design)
- [Assembly](#assembly)
- [Bill of Materials](#bill-of-materials)
- [Revision History](#revision-history)
- [Planned Features and Improvements (V2)](#planned-features-and-improvements-v2)
  

---

## Overview

The PCB is a custom 4-layer board designed around an ESP32-S3 module.

The hardware provides:

- ESP32-S3 main controller
- 7.3" E-Ink display interface
- 13.3" E-Ink display interface
- MicroSD card storage
- Li-Po battery support
- USB-C power input
- Battery charging and power-path management
- 3.3 V regulated supplies (LDOs)
- Accelerometer
- Status LEDs (BatteryManager)
- Reset and boot buttons
- Additional GPIO expansion
- SPI and I²C interfaces

The PCB is designed as a general-purpose embedded platform in addition to
its primary use as an E-Ink picture frame.

---

## Main Components

| Component | Part | Function | Connection |
|---|---|---|---|
| Main MCU | ESP32-S3-MINI | Main controller | USB-c, SPI, i2c, SDMMC, WiFi, Bluetooth,... |
| Battery charger | BQ25601 | Li-Ion/Li-Po charging and power-path management | i2c | 
| 3.3 V LDOs | ME6217 | 3.3 V supply generation | - |
| Accelerometer | LIS3DH | Motion/orientation detection | i2c |
| Storage | MicroSD | Image/data storage | SDMMC-4Bit |
|  E-Ink display connector and periphery | 7.3" E-Ink | display | SPI |
|  E-Ink display connector and periphery| 13.3" E-Ink | display | SPI |
| USB connector | USB-C | Power and USB connection | USB 2.0 |
| Battery connector | 3-Pin JST | External battery connection | NTC Temp. detection supported|

---

## Block Diagram

![Block Diagram](https://github.com/eInkSolutions/Hardware/blob/main/Images/Blockdiagram_grob.drawio.png)

## Power Architecture

![Detailed Power Path](https://github.com/eInkSolutions/Hardware/blob/main/Images/Blockdiagram_pwerpath.drawio.png)

The board can be powered either via the USB-C port or by an external battery. Power management and battery charging are handled by the **BQ25601** power management IC.

The board incorporates five **ME6217 3.3 V LDO regulators**. The main LDO supplies power to the ESP32-S3 and the LIS3DH accelerometer and is controlled by the main power switch. The remaining four LDOs supply the SD card, the 7.3-inch display driver, and the 13.3-inch display driver, which requires two separate regulators.

To minimize inrush currents and reduce overall power consumption, all LDOs except the main regulator are individually controlled by the ESP32-S3 via dedicated GPIO pins. This allows each peripheral to be powered independently and only when required.

## Main Controller

The **ESP32-S3** serves as the main microcontroller, responsible for overall system control and communication with all connected peripherals. It manages the display drivers, the BQ25601 power management IC, the SD card interface, and the accelerometer.

Furthermore, the ESP32-S3 controls the individual LDO regulators via its GPIO pins to optimize power consumption. Its integrated Wi-Fi and Bluetooth capabilities also provide wireless connectivity.

## E-Ink Displays

The board supports two types of E-Ink displays from Waveshare as well as the cheaper versions from Good Display:

- [Waveshare 7.3-inch E-Ink Spectra 6 Display](https://www.waveshare.com/7.3inch-e-paper-hat-e.htm?sku=27863)
- [Good Display 7.3-inch E-Ink Spectra 6 Display](https://buy-lcd.com/products/gdep073e01)
- [Waveshare 13.3-inch E-Ink Spectra 6 Display](https://www.waveshare.com/13.3inch-e-paper-hat-plus-e.htm?sku=29353) (not tested yet)
- [Good Display 13.3-inch E-Ink Spectra 6 Display](https://buy-lcd.com/products/gdep133c02) (not tested yet)

The corresponding display driver circuitry, normally provided by the Waveshare HAT and HAT+, is integrated directly into the board. Therefore, no additional driver boards are required.

## MicroSD Card

The board features an integrated MicroSD card slot, primarily intended for storing images and other data. The card is connected directly to the ESP32-S3 via a **4-bit SDMMC interface**, enabling efficient data transfer.

## Battery and Charging

The **[BQ25601](https://github.com/eInkSolutions/Hardware/blob/main/PictureFrame-HW_V1.0/Datasheets/bq25601.pdf)** is responsible for battery charging and power-path management. It supports simultaneous system operation and battery charging, allowing the board to remain operational while connected to an external power source.

During system startup, the BQ25601 must first be configured via the I²C interface. Only after the initial configuration has been completed successfully, battery charging should be enabled via a dedicated GPIO pin controlled by the ESP32-S3.

## Motion Sensor

The board is equipped with a **[LIS3DH](https://github.com/eInkSolutions/Hardware/blob/main/PictureFrame-HW_V1.0/Datasheets/DS_lis3dh.pdf) three-axis accelerometer** to detect the orientation of the frame. This allows the system to determine its current alignment and automatically adjust the displayed image to ensure that pictures are always displayed upright.

## USB-C

The board features an integrated USB-C 2.0 connector for power delivery and data communication. It supports an input current of up to **3 A**, provided that the connected power source can supply the required current. Additionally, the ESP32-S3 can be directly flashed and programmed via the USB-C connection, eliminating the need for an external programmer.

## Status LEDs

Two status LEDs are connected to the BQ25601 to provide visual feedback on the battery charging process and current charging status.

## Buttons and Switches

The board features several buttons and switches for power management and system control:

- **Main Power Switch:** Controls the enable pin of the main LDO, switching the main system power on and off.
- **Reset Button:** Resets the ESP32-S3.
- **Boot Button:** Allows the ESP32-S3 to enter its download mode for firmware flashing.
- **Shipping Mode Button:** Activates the shipping mode of the BQ25601 to minimize battery consumption during storage and transportation.

## Expansion Interfaces

The board provides **eight unused GPIO pins**, accessible through a dedicated pin header for connecting additional peripherals and hardware extensions.

Additionally, a dedicated SPI connector is available, allowing external SPI-based displays or other compatible peripherals to be connected.

The three auxiliary analog input pins of the LIS3DH are accessible via a dedicated pin header, allowing external analog signals to be connected for additional sensing applications.

## GPIO Assignment

The following table provides an overview of the ESP32-S3 GPIO assignments and their connections to the individual components.

![GPIO Assignment](https://github.com/eInkSolutions/Hardware/blob/main/Images/PinningList_ESP32-S3.png)

The original spreadsheet is also available for download: [PinningList_ESP32-S3.ods](https://github.com/eInkSolutions/Hardware/blob/main/PictureFrame-HW_V1.0/PinningList_ESP32-S3.ods).

## PCB Design

The PCB features a four-layer stack-up:

- **Top layer:** Signal routing and component placement
- **Layer 2:** Solid ground plane
- **Layer 3:** Power distribution
- **Bottom layer:** Signal routing

Most components are placed on the top side of the PCB. Only the two FPC connectors for the displays are located on the bottom side.

The PCB layout is available below:

- [Top Layer](https://github.com/eInkSolutions/Hardware/blob/main/Images/Layout_Top.pdf)
- [Bottom Layer](https://github.com/eInkSolutions/Hardware/blob/main/Images/Layout_Bottom.pdf)

For the complete PCB layout and schematics, see the [KiCad project](https://github.com/eInkSolutions/Hardware/blob/main/PictureFrame-HW_V1.0/).

## Assembly

The PCB was ordered from JLCPCB with most components already assembled (PCBA). Only a few larger components and through-hole (THT) components require additional manual assembly:

- **USB-C connector**
- **50-pin and 60-pin FPC connectors**
- **Main power switch**
- **Reset button**
- **Boot button**

## Bill of Materials

The complete Bill of Materials (BOM) is available in the KiCad project.

## Revision History

| Revision | Date | Description |
|---|---|---|
| V1.0 | 2026-09-30 | Initial hardware release. |

## Planned Features and Improvements (V2)

The following list contains ideas and planned improvements for a potential second hardware revision. Some features are still under consideration and require further evaluation.

### 1. Comfort & Usability

- [ ] **Spring-loaded microSD card slot**
  - Replace the current push-in/pull-out microSD connector with a push-push mechanism.
  - Allow the card to be inserted and ejected more conveniently.

- [ ] **Operation status LED**
  - Add an LED directly connected to an ESP32 GPIO.
  - Provide visual feedback about the device's operating state.

### 2. Cost Optimization

- [ ] **Replace ESP32-S3-MINI with ESP32-S3-WROOM**
  - Evaluate a module with castellated side pads instead of bottom-mounted contacts.
  - Potentially eliminate the need for X-ray inspection during PCBA.
  - Enable the use of the more affordable Economy PCBA service instead of Standard PCBA.
  - Compare module variants, dimensions and available memory configurations.

- [ ] **Find a more economical accelerometer**
  - Evaluate alternatives to the currently used LIS3DH.
  - Prefer a larger and easier-to-assemble package.
  - Avoid packages requiring X-ray inspection where possible.
  - Compare price, availability and technical specifications.

- [ ] **Consolidate display-related circuitry**
  - Investigate whether the power supply and driver circuitry for the 7.3" and 13.3" displays can be partially combined.
  - Reduce duplicated components where possible.
  - Simplify the overall design and reduce BOM costs.

### 3. Additional Features

- [ ] **Real-Time Clock (RTC)**
  - Integrate a dedicated RTC for independent timekeeping.
  - Maintain accurate time even without an active Wi-Fi connection.
  - Evaluate suitable RTC ICs and backup power requirements.

- [ ] **Additional time display**
  - Consider integrating a 7-segment display or another small display.
  - Provide a dedicated clock display for the picture frame.

- [ ] **Modular display adapter PCB**
  - Develop a separate adapter PCB for connecting different display types.
  - Support additional displays such as LCDs and alternative e-paper panels.
  - Define a standardized interface between the main PCB and display adapters.
  - Allow new display adapters to be developed without redesigning the main PCB.

### 4. Hardware Improvements

- [ ] **Redesign battery connector**
  - Use a smaller connector.
  - Change the connector orientation to a 90° side-facing configuration.
  - Improve cable routing and mechanical integration.

- [ ] **Evaluate external Flash memory**
  - Investigate whether additional external Flash memory provides any practical benefits.
  - Evaluate use cases such as storing image data, caching and firmware updates.
  - Determine whether the internal ESP32-S3 Flash is sufficient.
  - Consider OTA firmware updates as a potential application.

### 5. Platform & Architecture Considerations

- [ ] **Evaluate a reusable ESP32-S3 core board**
  - Consider separating the ESP32-S3, USB-C interface and battery management from application-specific circuitry.
  - Develop a reusable hardware platform for future projects.
  - Define standardized power and communication interfaces.
  - Evaluate the economic benefits of reusing a pre-assembled core board.

- [ ] **Evaluate modular hardware architecture**
  - Separate core functionality from application-specific hardware.
  - Allow different display and peripheral boards to be connected.
  - Keep the architecture flexible without unnecessarily increasing manufacturing costs.

*Note: The platform concept is still under consideration. Not every future project necessarily requires an ESP32-S3; low-power applications may benefit more from ESP32-C6 or other microcontrollers.*
