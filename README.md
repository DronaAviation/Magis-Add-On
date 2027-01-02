# Magis Add-Ons for PRIMUSX

This repository provides example code and prebuilt firmware (.hex) files for external modules (Add-Ons) compatible with the Magis drone firmware. Add-Ons include sensor modules, motor modules, and other peripheral extensions that enhance Magis-powered drones.

Each add-on folder has:

- `PlutoIde/`: `PlutoPilot.cpp` (the program) and `plutoide.ini` (the project settings).
- `PlutoBlocks/`: the block program (`.plutoblocks`) for PlutoBlocks V4 with the PrimusX board, and a picture of it
  (`PlutoBlocksRef.png`). `NoRef` means there is no block version.

Ready-to-flash firmware is in `hex/`, named `<Project Code>_<version>.hex`.

## Wiring

Pin10 on the receiver port works as GPIO and PWM only. The add-ons that use the ADC port on Primus V5/X2
(AudioSense, GasSense-2, GasSense-06, GasSense-135, LightSense and UVSense) are not included: PRIMUSX has no ADC port.

| Add-On | Project Code | Connect to | Blocks |
|---|---|---|---|
| FlameSense | PX_FLMSN | Pin10 (receiver port) | Yes |
| GlowLite | PX_GLITE | Pin10 (receiver port) | Yes |
| Hooter | PX_HOOTR | Pin10 (receiver port) | Yes |
| Hovercraft | PX_HOVER | Motor ports M5 and M8 (lift), M6 (left thrust) and M7 (right thrust) | No |
| IRShield (`IR_sensor`) | PX_IRSHD | Pin10 (receiver port) | Yes |
| LaserTag | PX_LASRT | Pin10 (receiver port) | Yes |
| MiniClaw 2.0 | PX_MCLAW | Pin10 (receiver port) | Yes |
| RC Connect | PX_RxPPM | Pin10 (receiver port), PPM signal | Yes |
| SkyBanner | PX_SKYBN | I2C on the Unibus: Pin6 (SDA), Pin7 (SCL) | No |
| X-Ranging | PX_XRANG | Unibus: I2C, and Pin9, Pin10, Pin13, Pin15 for the four lasers | No |
| X-Hybrid | PX_XHYBD | Motor ports M1 (left wheel) and M4 (right wheel) | No |
| X-Rover | PX_XROVR | Motor ports M1 (left wheel) and M4 (right wheel) | No |

Unibus power pins: 3.3 V is Pin20, GND is Pin11 and Pin12. Keep sensor signals at or below 3.3 V.

## Using an add-on

- **Flash it:** use the add-on's file from `hex/`.
- **Use blocks:** open the `.plutoblocks` file in PlutoBlocks V4, or build the program from the picture.
- **Change it:** copy its `PlutoPilot.cpp` over `src/main/API/PlutoPilot.cpp` in the Magis project and build for `PRIMUSX`.

The programs run while Developer Mode is on. Test with the propellers off first: FlameSense and LaserTag take off by
themselves when the sensor triggers, if the arm switch is on.

Hovercraft: keep the arm switch off and hold the craft down. Both lift fans go to full power as soon as Developer Mode
turns on. It has no reverse, because M5 to M8 spin one way only.

## Differences from the MagisV2 versions

- **LaserTag:** the block program takes off when Pin10 reads 0, so it needs a sensor that reads 1 when idle. The C++
  program detects the idle level itself.
- **X-Hybrid and X-Rover:** the right wheel motor goes on M4, not M2. M1 spins in opposite directions for forward in the
  two programs, because the motor wires are swapped on the rover, so do not swap their firmware files. If a wheel runs
  backward, swap its `_FWD` and `_REV` values in `PlutoPilot.cpp`.
- **X-Ranging:** Magis has no built-in obstacle avoidance, so the program does it, with the MagisV2 values. The LED
  turns red if the lasers stop answering; obstacles are not avoided after that until a restart.
- **SkyBanner:** the program drives the display itself. The screen is off outside Developer Mode, and the battery
  percentage is estimated from the voltage.
