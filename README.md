# NUCLEO-C5A3ZG M.2 SerialMemory Connector Application with QSPI Display

This is a collection of new functionalities demonstrated on NUCLEO-C5A3ZG, such as:
- New IO Pin concept, use pin names and related APIs for intuitive coding
- Board STM32 package related datasheet pinout and alternate function table C coded 
- Board schematics and netlist C converted so you can use most board component's pin name instead of the STM32's
- I2C IO Bit bang implementation with speed calibration using ARM Core Debug cycle counter, compiler vendor and optimisation proof.
- LED handler to support blinking and PWM dimming.
- M2/Serial Memory special demo which drives a QSPI Display from STDES-MB2469 board (ST77916 and CF4320F)
  https://www.tslcd.com/tsd-1-8-inch-round-tft-lcd-360-x-rgb-360-resolution_p1092.html
- User and Boot key button handling (pressed with debounce, hot key when pressed over 5 sec)
- Morpho header used as SW demo selector using 2 jumpers on CN7 pin 1,2,3,4

---

## Features Demonstrated in This Example

- IO Pin name advanced support and API
- I2C Single Master emulation by IO with auto speed tuning
- Board components pin name support
- User and Boot key pressed detection
- LED blinking and dimming support
- M.2/ Serial Memory connector driving a QSPI Display

---

## Build application

### Build application for development

- open `./STM32C5_M2SM_QSPI/C5_1M_M2SM.eww` with IAR EWARM v9.60.3
- click on build icon

---

## Execute application

### When application is built for development

- plug a QSPI Display add-on board in the M.2 connector if available
- connect USBC cable to the Nucleo Debug port
- reset or use the go button to launch the application

## Feedback and contributions

Please refer to the [CONTRIBUTING.md](CONTRIBUTING.md) guide.
