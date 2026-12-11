# Plane wiring: Lumenier LUX F7 HD (INAV) + Flite Test plane

![Wiring diagram](wiring.svg)

Diagram source: [`wiring.dot`](wiring.dot). Re-render with `dot -Tsvg wiring.dot -o wiring.svg`.
Line colour = actual wire colour. A two-colour line is a +/− power pair. Dashed = not used.

## Flight controller ← 8-pin ESC cable (plugged into the bottom connector, far end cut off)
Wire order right → left with the board face up. Labels come from the LUX F7 (non-HD) manual. **Check with a multimeter before connecting a battery.**

| Wire colour | FC signal | Connects to |
|---|---|---|
| 🔴 red | VBAT | battery pigtail **+** (powers the board, battery voltage reading) |
| ⚫ black | G | battery pigtail **−** |
| 🟢 green | CURR | nothing (tape off) |
| 🟡 yellow | R6 / ESC telemetry | nothing (tape off) |
| ⚪ white (next to yellow) | S1 | aileron L servo signal* |
| ⚪ white | S2 | aileron R servo signal* |
| ⚪ white | S3 | elevator servo signal* |
| ⚪ white (far right) | S4 | rudder servo signal* |

\* Which servo each output drives comes from INAV's Mixer tab. Confirm with the servo test (USB only, no battery) and label each white wire.

## Flight controller pads (solder: the only 3 joints)
| Pad (left edge) | INAV | Connects to | Suggested jumper colour |
|---|---|---|---|
| **LED** | S5 = motor | ESC 3-pin lead **signal** (white/yellow) | 🟡 as on the ESC lead |
| **RX6** | UART6 RX | receiver **Serial TX** pin (CH2 on the 5CH Micro) | 🟠 orange |
| **TX6** | UART6 TX | receiver **Serial RX** pin (CH3 on the 5CH Micro) | 🔵 blue |

TX and RX cross over: receiver TX → FC RX6, receiver RX → FC TX6.

## Power
| From | To | Wires |
|---|---|---|
| LiPo XT30 main lead | ESC BAT +/− | 🔴⚫ unchanged |
| LiPo pigtail | 8-pin cable red/black (VBAT/G) | 🔴⚫ lever connectors |
| ESC 3-pin lead red/black (5V BEC) | servo power rail **in** | 🔴⚫ |
| Servo power rail **out** | each servo's + / − | 🔴🟤 servo lead red/brown |
| Servo power rail **out** | receiver + / − (any channel) | 🔴⚫ |

Ground is shared through the battery negative: the ESC, the board (black wire) and the rail are all on the same ground. Don't power servos from the board's 5V pad.

## Battery voltage on the TX16S
The board measures the pack voltage on the red VBAT wire and sends it to the receiver over CRSF (the FC TX6 → receiver RX wire). The receiver relays it to the TX16S. **The receiver's own battery voltage-sense lead is no longer needed. Remove it**, so the radio doesn't get two competing battery readings.
- INAV: telemetry is on by default (Configuration tab → Telemetry). In the Setup tab, compare the voltage with a multimeter and adjust `vbat_scale` if needed.
- ELRS: telemetry ratio must not be Off (ELRS Lua script on the TX16S).
- TX16S: Model → Telemetry → delete the old battery sensor, then **Discover new sensors**. Battery voltage appears as `RxBt`, alongside `Curr`/`Capa`/`Bat%` if current sensing is set up. Link quality, RSSI, and later GPS speed and altitude also come over the same link.

## Receiver (BetaFPV ELRS PWM)
- Plug female Dupont or servo-extension jumpers onto the receiver pins, so no soldering is needed at the receiver.
- In the ELRS web UI (`http://10.0.0.1` on the "ExpressLRS RX" WiFi, TX off, about 60 s after power-up):
  - On the Model tab, set the serial-capable pin to **Serial TX**. Its partner pin becomes **Serial RX**. Protocol CRSF.
  - On the 5CH Micro that's **CH2 = TX, CH3 = RX**. Use whatever pins the web UI shows for your unit.

## INAV settings
- **Ports:** Serial RX **off** on UART1, **on** for UART6. Receiver protocol CRSF.
- **Outputs:** motor protocol Standard PWM, servos 50 Hz. Check S5 = motor and S1–S4 = servos.
- **Mixer:** Airplane, ailerons + elevator + rudder.

## Before the first battery (prop off)
1. Multimeter: black ↔ GND pad beeps, red ↔ GND does **not**.
2. Battery on red/black only: the Setup tab shows the pack voltage.
3. Servo test on USB to identify the white wires, then wire everything.
4. Receiver tab: sticks move the right channels. Surfaces move the right way. Angle mode pushes back toward level. Failsafe works.
