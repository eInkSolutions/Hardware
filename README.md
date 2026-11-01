# E-Ink Display Frame – Hardware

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
| 3.3 V LDOs | ME | 3.3 V supply generation | - |
| Accelerometer | LIS3DH | Motion/orientation detection | i2c |
| Storage | MicroSD | Image/data storage | SDMMC-4Bit |
|  E-Ink display connector and periphery | 7.3" E-Ink | display | SPI |
|  E-Ink display connector and periphery| 15.3" E-Ink | display | SPI |
| USB connector | USB-C | Power and USB connection | USB 2.0 |
| Battery connector | 3-Pin JST | External battery connection | NTC Temp. detection supported|

---

## Block Diagram
![Block Diagram](https://github.com/eInkSolutions/Hardware/blob/main/Images/Blockdiagram_grob.drawio.png)
![Block Diagram detailed Power Path]([https://github.com/eInkSolutions/Hardware/blob/main/Images/Blockdiagram.drawio.png](https://github.com/eInkSolutions/Hardware/blob/main/Images/Blockdiagram_pwerpath.drawio.png))


