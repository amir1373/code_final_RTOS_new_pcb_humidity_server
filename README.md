# STM32F0 RTOS Humidity and GSM Sensor Controller

## Overview

This is a legacy STM32 embedded firmware project for a field sensor/controller node built around an STM32F051R8 microcontroller. The system reads analog temperature/humidity-style sensor inputs, monitors digital detection inputs, drives relay/alarm outputs, presents local status on a multiplexed seven-segment user interface, and communicates with a GSM modem for remote reporting and configuration.

The project is preserved as an engineering portfolio artifact: it shows a complete embedded control application with RTOS tasking, STM32 HAL/LL peripheral use, flash-backed configuration storage, a cellular modem command layer, and hardware-facing GPIO/ADC logic. The repository has been cleaned for public release while keeping the original firmware architecture and vendor project files intact.

## Hardware Architecture

- MCU: STM32F051R8Tx, STM32F0 family, LQFP64 package.
- Clocking: external HSE and LSE paths configured through CubeMX.
- Analog inputs: ADC channels for sensor measurements plus internal Vref, Vbat, and temperature sensor channels.
- Cellular modem: SIM800-class GSM/GPRS modem controlled with AT commands over USART1.
- Local serial/field interface: USART2 with direction-control GPIO, consistent with RS-485 style half-duplex hardware.
- User interface: multiplexed seven-segment display pins, menu/navigation keys, and status indicators.
- Outputs: relay outputs, alarm output, modem power/reset control, and power-supply reset control.
- Nonvolatile settings: STM32 flash EEPROM emulation using the final flash pages.

## Firmware Architecture

The project follows a CubeMX-generated STM32 structure with user firmware concentrated in `Src/main.c` and supporting startup, interrupt, HAL MSP, and EEPROM-emulation modules.

- `UiTask`: local menu/display handling, relay decisions, threshold logic, settings preparation, and warning state management.
- `GSMTask`: periodic GSM/GPRS communication, HTTP reporting/configuration exchange, signal-quality polling, balance/location queries, and modem recovery.
- `SensorTask`: ADC sampling windows, analog conversion, input detection, sensor validity checks, and report-frame preparation.
- Interrupts: `SysTick_Handler()` maintains timing counters used by tasks; USART IDLE and DMA interrupts support circular-buffer reception.
- Storage: `Src/eeprom.c` implements ST flash EEPROM emulation; settings are mapped through virtual addresses.
- Communication: USART1 handles the GSM modem; USART2 is configured with DMA receive and a TX direction pin for field communication.

## Features

- FreeRTOS CMSIS-RTOS v1 task model.
- STM32 HAL and LL peripheral drivers.
- ADC-based temperature/humidity-style sensing.
- Internal Vref-based supply/reference measurement.
- SIM800-style AT command modem control.
- GPRS HTTP POST/read workflow for report and configuration exchange.
- GSM signal-quality, balance, and cell-location helper flows.
- Flash EEPROM emulation for persistent settings.
- Multiplexed seven-segment display and keypad-driven local menu.
- Relay/alarm output logic tied to sensor and digital-input states.
- DMA circular receive buffers for USART channels.

## Technologies Used

- STM32F0 / STM32F051R8Tx
- STM32CubeMX 5.3.0 project metadata
- STM32Cube FW_F0 V1.10.1
- IAR Embedded Workbench for Arm / EWARM V8
- FreeRTOS through CMSIS-RTOS v1
- STM32 HAL and LL drivers
- UART, DMA, ADC, RTC, GPIO, NVIC, SysTick
- SIM800-compatible GSM/GPRS AT command interface
- Flash EEPROM emulation

## Build Instructions

The original project is configured for IAR EWARM and CubeMX-era STM32 generation.

1. Install IAR Embedded Workbench for Arm with STM32F0 support.
2. Open `EWARM/Project.eww`.
3. Build the `code_final_pcb` project configuration.
4. Flash and debug using the configured ST-LINK/SWD workflow.

CubeMX metadata is preserved in `code_final_pcb.ioc`. If regenerating code, use caution and keep user-code sections intact; this is a legacy project and regeneration with newer CubeMX versions may alter generated files.

## Repository Structure

- `Src/`: application firmware, generated initialization code, RTOS task bodies, interrupts, and EEPROM emulation.
- `Inc/`: project headers, FreeRTOS configuration, HAL configuration, and pin definitions.
- `Drivers/`: STM32 HAL and CMSIS driver sources generated/copied with the project.
- `Middlewares/`: FreeRTOS middleware.
- `EWARM/`: IAR Embedded Workbench project, debugger files, startup assembly, and linker configuration.
- `sensor_node_sample/`: related STM32 sensor-node experiment retained as reference material.
- `sensor_python_steinhart/`: thermistor calculation helper/reference material.
- `Images/`: original hardware/project photos retained for portfolio context.
- `Docs/`: public-release review notes and engineering cleanup notes.

## Images / Media

![Hardware photo](Images/photo_2019-04-13_08-37-42.jpg)

![Prototype photo](Images/WhatsApp_Image_2018-12-28_at_5.29.51_PM.jpeg)

## Engineering Notes

This firmware reflects a practical embedded system built under real hardware constraints: limited flash/RAM, cellular-network unreliability, sensor calibration, persistent field configuration, and local operator interaction without a rich display. The code uses RTOS tasks to separate UI, GSM communication, and sensor acquisition, while simple interrupt counters provide timing across the system.

The GSM layer is intentionally conservative and delay-driven, which is common in early SIM800 integrations where modem timing dominates reliability. The EEPROM emulation places persistent settings near the end of flash, so linker layout and flash usage should be checked before increasing firmware size. UART DMA and IDLE-line receive handling reduce polling overhead but require hardware regression testing if buffer sizes or framing behavior change.

For public release, deployment-specific identifiers, phone numbers, and backend URLs have been replaced with placeholders. Restore real values through a private configuration path before field use.

## Status

Archived legacy embedded systems project prepared for public portfolio release. The repository is suitable for review as an STM32/FreeRTOS/GSM sensor-controller implementation, but it has not been rebuilt or hardware-regression-tested during this cleanup pass.

## Suggested GitHub Metadata

- Description: Legacy STM32F0 FreeRTOS sensor controller with GSM/GPRS reporting, flash EEPROM settings, ADC sensing, relay outputs, and seven-segment UI.
- Topics: `stm32`, `stm32f0`, `freertos`, `embedded-systems`, `gsm`, `sim800`, `uart`, `dma`, `adc`, `eeprom-emulation`, `iar-ewarm`, `iot`, `industrial-automation`
