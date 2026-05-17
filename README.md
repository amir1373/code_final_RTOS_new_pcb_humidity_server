# GSM Monitoring Device Firmware

STM32/FreeRTOS firmware for a GSM monitoring and humidity-sensing device.

## What This Repository Contains

- `Src/` and `Inc/` - application source and headers.
- `Drivers/` - STM32 HAL/CMSIS driver files.
- `Middlewares/` - middleware components, including RTOS-related code.
- `EWARM/` - IAR Embedded Workbench project files.
- `Docs/` and `Images/` - project documentation and visual references.
- `sensor_node_sample/` and `sensor_python_steinhart/` - sensor-side examples/utilities.
- `code_final_pcb.ioc` - STM32CubeMX project configuration.

## Development

Use STM32CubeMX to inspect or regenerate the `.ioc` configuration, and use the configured embedded toolchain/project files for firmware builds. When regenerating code, keep user-code sections intact.

## Hardware Notes

Before flashing to hardware, confirm the target PCB revision, modem wiring, humidity sensor configuration, RTOS task timing, and serial/network settings.

## Safety

This firmware interacts with physical electronics. Test on a bench setup first, verify power and communications wiring, and keep production credentials out of source control.