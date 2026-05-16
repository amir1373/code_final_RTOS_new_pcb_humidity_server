# Public Release Review

This repository was prepared for publication as a legacy STM32 embedded firmware project.

## Sensitive Data Review

The following public-release risks were found during cleanup:

- Hardcoded device ID and validation code defaults in `Src/main.c`.
- Hardcoded test SMS phone numbers in `Src/main.c` and duplicate backup files.
- A production-looking HTTP backend domain in `Src/main.c` and duplicate backup files.
- Scratch files containing ID/validation-code data and phone numbers.
- An old WiFi timer sample containing SSID/password strings.
- Generated IAR logs and live-watch output that could contain runtime data.

Actions taken:

- Replaced the active firmware defaults with public placeholders in `Src/main.c`.
- Removed duplicate backup/scratch files that repeated the same sensitive values.
- Removed generated logs, build outputs, binary archives, and local spreadsheet artifacts.
- Added `.gitignore` coverage for STM32, IAR, compiler, log, archive, and local-machine artifacts.

Before using this firmware on hardware again, restore project-specific deployment values through a private configuration process and do not commit real credentials or phone numbers.

## Lightweight Code Review Notes

- The firmware is a legacy embedded implementation with many module-level globals shared between FreeRTOS tasks and interrupt handlers. This matches the original project style but would benefit from `volatile` qualifiers and narrower ownership if actively maintained.
- UART receive handling uses DMA circular buffers and IDLE interrupts. Buffer boundary handling should be retested on hardware before deployment changes.
- Several GSM/HTTP paths use blocking `osDelay()` waits. That is acceptable for this legacy design, but it affects task latency and recovery behavior.
- `SysTick_Handler()` increments many application counters directly inside the interrupt. This is functional but relatively heavy for an ISR.
- The EEPROM emulation uses the final flash pages of the STM32F051R8 device. Confirm linker memory layout and flash page usage before changing image size.
- The public release intentionally avoids broad firmware rewrites so the original behavior and CubeMX/IAR project structure remain recognizable.
