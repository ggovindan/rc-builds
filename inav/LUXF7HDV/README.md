# INAV 9.1.0 for Lumenier LUX F7 HD (LUXF7HDV) — unofficial port

Tracks issue #1. Untested on hardware: bench-test everything with the **prop off** before flying.

- `inav_9.1.0_LUXF7HDV.hex`: firmware built from INAV tag `9.1.0` with the target in `target/`
- `target/`: copy to `src/main/target/LUXF7HDV/` in an INAV checkout to rebuild
- `betaflight-LMNR-LUXF7HDV.config`: Betaflight pin map the port is based on (also matches `betaflight/config` `configs/LMNR/LUXF7HDV/config.h`)

## Rebuild
```
git clone -b 9.1.0 https://github.com/iNavFlight/inav && cd inav
cp -r <rc-builds>/inav/LUXF7HDV/target src/main/target/LUXF7HDV
mkdir build && cd build && cmake -G Ninja .. && ninja LUXF7HDV
```
(cmake downloads the ARM toolchain itself. Re-run cmake after adding or removing files in the target dir.)

## Before flashing
In Betaflight CLI run `diff all` and save the output (also save `dump`). Then flash in INAV Configurator: Load firmware [Local] → **Full chip erase**. If the board won't connect, hold BOOT while plugging in USB.

## Outputs (plane defaults, set in `target/config.c`)
| INAV output | Betaflight resource (match to the silkscreen) | Pin / timer | Default use |
|---|---|---|---|
| S1 | MOTOR 1 | PC8 / TIM8 | servo |
| S2 | MOTOR 2 | PC9 / TIM8 | servo |
| S3 | MOTOR 3 | PB0 / TIM3 | servo |
| S4 | MOTOR 4 | PB1 / TIM3 | servo |
| S5 | LED_STRIP | PA15 / TIM2 | **motor (ESC)** |

Pad names come from Betaflight resource names, not the silkscreen: match them to the pads using Lumenier's wiring diagram. **This layout assumes the LED_STRIP pin (PA15) is a solderable pad.** If it isn't, the board only gives 1 motor + 2 servos (one motor timer for the ESC, one for servos). Then use a single aileron servo, or a Y-cable with one aileron servo mounted mirrored.

After flashing and picking the airplane mixer, **check in the Outputs tab that S5 is the motor and S1–S4 are servos before wiring anything.**

A motor and a servo can't share a timer, so the ESC goes on the LED pad and the 4 motor pads drive servos. The Mixer tab shows which servo output each surface lands on. Keep the LED_STRIP feature off, or S5 is lost. To use the board on a quad, set TIM2/TIM3/TIM8 back to AUTO in the Outputs tab, and the ESC goes on M1–M4.
PA8 (TIM1) has a timer in Betaflight's config but no assigned function, so it's left out.

## Ports
| UART | Pins | Betaflight default | INAV default |
|---|---|---|---|
| UART1 | PA9/PA10 | Serial RX | firmware default Serial RX, but no UART1 pad is exposed (probably only on the 6-pin HD plug): move RX to UART6 |
| UART2 | PA2 TX only | ESC telemetry | — |
| UART3 | PC10/PC11 | MSP (likely the HD air-unit plug) | set MSP DisplayPort for HD OSD |
| UART4 | PA0/PA1 | — | free (GPS) |
| UART5 | PC12/PD2 | — | free |
| UART6 | PC6/PC7 | — | **Serial RX, CRSF (ELRS), set in the Ports tab.** TX6/RX6 pads on the left edge |

Other hardware: MPU6000 on SPI1 (CS PC4, CW270), 16 MB W25Q128 blackbox flash on SPI2 (CS PB12), I2C1 PB8/PB9 for external baro/compass, VBAT PC0, current PC1 (scale 179), beeper PB2 (inverted), status LED PA3. The board has no analog OSD chip (it's HD-only).

## Board pads and connectors (from photos)
- **Top edge:** GND, 5V, RX4, TX4, SDA, SCL, boot button. Keep these free for a GPS with compass later (UART4 + I2C).
- **Left edge:** BZ−, BZ+, (unlabeled, probably GND), 5V, **LED** (= INAV S5), **TX6**, **RX6**.
- **Bottom:** 8-pin connector for a 4-in-1 ESC (pinout below).
- **Right side:** 6-pin connector, probably for a DJI/HD air unit.
- **Back:** M5/M6 pads and a "BT_Module UART_6" footprint. M5/M6 have no assigned pin in Betaflight's map and are **not used** by this firmware.

### 8-pin ESC cable
Wire order right → left with the board face up. Labels come from the older LUX F7 (non-HD) manual. They match the colors, but check before connecting a battery.

| Wire | Manual label | Plane use |
|---|---|---|
| white (far right) | S4 | servo signal |
| white | S3 | servo signal |
| white | S2 | servo signal |
| white | S1 | servo signal |
| yellow | R6 (non-HD board; on the HD board ESC telemetry is UART2 per Betaflight) | not used, cap it off |
| green | CURR | not used, cap it off |
| black | G | battery − |
| red | VBAT | battery + (powers the board, battery voltage reading) |

**Checks before connecting a battery**
1. Multimeter beep test: black to the GND pad beeps, red to GND does **not** beep.
2. Connect the battery to red/black only. INAV's Setup tab should show the pack voltage.
3. On USB only (no battery), find which servo each white wire drives: power a servo from the ESC BEC, touch its signal to one white wire and move the sticks.

## Plane wiring (minimum soldering: 3 joints on the board + 1 tap on the ESC battery leads)
Full colour diagram and tables: [WIRING.md](WIRING.md).
```
Battery ──► ESC ──► motor (unchanged)
   │         └─ ESC 3-pin lead: red/black ─► receiver CH1 +/− (5V BEC; receiver = servo power rail)
   │                            signal ────► LED pad (S5)        ← solder 1
   └─ tap on ESC battery leads ─► 8-pin cable red/black (board power + battery voltage)  ← solder 4

8-pin cable whites (S1–S4) ─► servo signal wires
servo red/brown ─► receiver CH4 +/− (ailerons, Y-lead), CH5 +/− (elevator + rudder, Y-lead)

ELRS receiver: 5V/GND from the ESC on CH1 (signal pins pulled from all plugs on it)
               TX ─► RX6 pad                                       ← solder 2
               RX ─► TX6 pad                                       ← solder 3
```
- Cut one plug off the 8-pin cable (both ends are identical). Join the wires with lever connectors or Dupont crimps, without soldering.
- For the 3 board wires, solder half of a servo extension lead or Dupont jumper to each pad.
- Power the servos from the ESC BEC, not the board's 5V pad. Ground is shared through the 8-pin cable's black wire.
- In INAV:
  - **Ports tab:** Serial RX off on UART1, on for UART6 (CRSF).
  - **Outputs tab:** motor protocol Standard PWM.

## Bench checklist (prop off)
1. Board alignment: tilt nose down/up and roll left/right on the Setup tab and check the 3D model follows. If not, change `align_board_yaw`. The gyro alignment (CW270) came from Betaflight.
2. 6-position accelerometer calibration.
3. VBAT reading matches a multimeter. Adjust `vbat_scale`.
4. Receiver tab: sticks move the right channels.
5. `feature PWM_OUTPUT_ENABLE` is on (otherwise no servo or ESC signal at all).
6. Each servo output moves the right surface the right way. Check the ESC arms on S5 and spins the motor, without the prop on.
7. Angle mode: tilt the plane by hand and check the surfaces push back toward level.
8. Failsafe.
9. Blackbox: check the Blackbox tab sees the 16 MB flash.

## Flash log (2026-12-10)
- Saved the Betaflight 4.3.0 config to `backup/`: `diff all`, `resource`, `timer`, `serial`. The board's live pin config matched the unified-target file exactly.
- Flashed over DFU with a full chip erase: `dfu-util -a 0 -s 0x08000000:mass-erase:force:leave -D inav_9.1.0_LUXF7HDV.bin`. The .bin is the hex converted with `arm-none-eabi-objcopy -I ihex -O binary`.
- After boot: INAV/LUXF7HDV 9.1.0. Gyro and accelerometer are MPU6000 and both report OK. FlashFS reports 16 MB. The timer modes came out as TIM2=MOTORS and TIM3/TIM8=SERVOS. UART1 is set to Serial RX.
- No baro or compass is fitted, so the first boot auto-detect set `baro_hardware` and `mag_hardware` to NONE. When you add a GPS module with a compass, set `mag_hardware = AUTO`, then save.
- To go back to Betaflight: flash the Betaflight `LUXF7HDV` firmware, then paste `backup/bf-4.3.0-diff-all.txt` into its CLI.
