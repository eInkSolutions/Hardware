# E-Ink Display Frame – Hardware
![3D-Picture of PCB](https://github.com/eInkSolutions/Hardware/blob/main/Images/E-Ink_Bilderrahmen3D.png)

Custom ESP32-S3 based hardware platform for a battery-powered E-Ink display frame.

This document describes the hardware, electrical connections, power architecture,
interfaces and major components of the PCB.

> **Scope:** This README documents the hardware only. Software, firmware,
> communication protocols and image-processing pipelines are not covered here.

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

---

## Overview

The PCB is a custom 4-layer board designed around an ESP32-S3 module.

The hardware provides:

- ESP32-S3 main controller
- 7.3" E-Ink display interface
- 15.3" E-Ink display interface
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

The board supports two types of E-Ink displays:

- [Waveshare 7.3-inch E-Ink Spectra 6 Display](https://www.waveshare.com/7.3inch-e-paper-hat-e.htm?sku=27863)
- [Waveshare 13.3-inch E-Ink Spectra 6 Display](https://www.waveshare.com/13.3inch-e-paper-hat-plus-e.htm?sku=29353)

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

