# Plane wiring: Lumenier LUX F7 HD (INAV) + Flite Test plane

![Wiring diagram](wiring.svg)

Diagram source: [`wiring.dot`](wiring.dot). Re-render with `dot -Tsvg wiring.dot -o wiring.svg`.
Line colour = actual wire colour. A two-colour line is a +/− power pair. Dashed = not used.

## Flight controller ← 8-pin ESC cable (plugged into the bottom connector, far end cut off)
Wire order right → left with the board face up. Labels come from the LUX F7 (non-HD) manual. **Check with a multimeter before connecting a battery.**

| Wire colour | FC signal | Connects to |
|---|---|---|
| 🔴 red | VBAT | tap on the ESC red battery lead (powers the board, battery voltage reading) |
| ⚫ black | G | tap on the ESC black battery lead |
| 🟢 green | CURR | nothing (tape off) |
| 🟡 yellow | R6 / ESC telemetry | nothing (tape off) |
| ⚪ white (next to yellow) | S1 | aileron L servo signal* |
| ⚪ white | S2 | aileron R servo signal* |
| ⚪ white | S3 | elevator servo signal* |
| ⚪ white (far right) | S4 | rudder servo signal* |

\* Which servo each output drives comes from INAV's Mixer tab. Confirm with the servo test (USB only, no battery) and label each white wire.

## Flight controller pads (solder: the 3 joints on the board; the 4th is the ESC battery-lead tap below)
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
| ESC battery leads (tap) | 8-pin cable red/black (VBAT/G) | 🔴⚫ solder + heat-shrink |
| ESC 3-pin lead red/black (5V BEC) | receiver **CH1** + / − | 🔴⚫ signal pin pulled out of the plug |
| Receiver **CH4** + / − | Y-lead → aileron L and aileron R + / − | 🔴🟤 servo red/brown |
| Receiver **CH5** + / − | Y-lead → elevator and rudder + / − | 🔴🟤 servo red/brown |

### Board power: tap on the ESC battery leads
The board takes its power and battery voltage from the ESC's own battery leads, so every pack just plugs into the ESC's XT30 as usual. There's no second plug to forget.
1. Battery unplugged. Strip a ~5 mm window in the middle of the ESC's red battery lead without cutting it. Wrap the board's **red** wire around it, solder and heat-shrink.
2. Do the same with the board's **black** wire on the ESC's black lead. Easier: solder both thin wires onto the back of the ESC's XT30 next to the thick wires.
3. Multimeter before any battery: red ↔ black must **not** be shorted.

Don't use the ESC's 3-pin lead for this. It only carries 5V from the BEC, not battery voltage.

### The receiver is the servo power rail
The receiver's **+** pins are all joined, and so are its **−** pins. The ESC's 5V BEC plugs into CH1 and powers the receiver, and those rows pass the power on to every servo. No separate rail board is needed.
- **Pull the signal pin out of every plug that goes on the receiver** (ESC, both Y-leads or the servo plugs on them). Lift the small plastic latch with a needle, slide the pin out and tape it. The servo and ESC signals go to the flight controller instead. The receiver's own CH1/CH4/CH5 signal pins stay unconnected.
- **Why the Y-leads:** CH2/CH3 carry the serial wires to the flight controller, so only CH1, CH4 and CH5 are free: 3 slots for 5 power plugs (ESC + 4 servos). Each Y-lead shares **power only**. Every servo still has its own signal wire to its own flight controller output.
- Use only one 5V source (the ESC BEC). Ground is shared through the battery negative: the ESC, the board (black wire) and the receiver are on the same ground. Don't power servos from the board's 5V pad.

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

## INAV settings (bench-tested 2026-12-25, checked again mounted in the plane)
Full working config: [`backup/inav-9.1.0-diff-all-mounted.txt`](backup/inav-9.1.0-diff-all-mounted.txt), board mounted flat, arrow to the nose, accelerometer calibrated in the plane. Restore it in the CLI by pasting the file, then `save`. (`backup/inav-9.1.0-diff-all-bench-ok.txt` is the earlier loose-board config, which had the wrong control directions: don't use it.)
- **Outputs on:** `feature PWM_OUTPUT_ENABLE` (Configuration tab: "Enable motor and servo output"). **Off by default: without it the servos stay limp and the ESC never gives its ready beeps**, even though INAV shows the outputs moving.
- **Ports:** Serial RX **off** on UART1, **on** for UART6. Receiver protocol CRSF.
- **Outputs:** motor protocol Standard PWM, servos 50 Hz. S1/S2 = ailerons, S3 = elevator, S4 = rudder, S5 = motor. Mixer: `smix 0 1 0 -100`, `smix 1 2 0 -100`, `smix 2 3 1 -100`, `smix 3 4 2 100`.
- **Control directions: fix them on the board, not the radio.** INAV expects aileron right, elevator forward and rudder right to arrive *high*. If a radio channel is reversed and the mixer reverses it back, the stick still moves the surface the right way, but Angle mode and the gyro damping work **backwards**, which would crash the plane. So: set the radio so the Receiver tab reads high for stick right / stick forward, then reverse servos in the INAV mixer until each surface moves the right way. Finally check that Angle mode pushes back toward level: right wing down → ailerons roll it left; nose down → elevator back edge up.
- **Modes:** ARM on CH5 (TX16S switch SF) high. CH6 (switch SB): 1000 = Angle, 1500 = Horizon, 2000 = Manual. No barometer or GPS, so no altitude hold yet.
- **Launch mode (throw launch):** CH7 (switch SC) far position (2000) = NAV LAUNCH. Arm with it on and throttle up: the motor stays stopped until a throw is detected, then starts after `nav_fw_launch_motor_delay = 500` (0.5 s, raised from 100 so the prop starts clear of your hand), climbs wings-level at 18° at about 70% throttle, and hands back control after 5 s or any stick movement. Turn SC off once flying.
- **Settings are locked while armed or while the arm switch is on:** disarm (SF) before changing anything in the CLI or Configurator.

## TX16S model
- Plain channels only: CH1 Ail, CH2 Ele, CH3 Thr, CH4 Rud, all 100%, no switches on the lines. On this radio **CH1, CH2 and CH4 are set to INV** on the Outputs page so that INAV reads aileron right, elevator forward and rudder right as high (see "Control directions" above). INAV does the plane mixing now. Remove old plane mixes, throttle cuts and **Special Function overrides** (an old SA override held CH2–CH4 at center).
- CH5 = SF (arm), CH6 = SB (modes).
- Receiver serial wires: if INAV sees no receiver, swap TX/RX at the receiver first. It fixed it here.

## Before the first battery (prop off)
1. Multimeter: black ↔ GND pad beeps, red ↔ GND does **not**.
2. Battery on red/black only: the Setup tab shows the pack voltage.
3. Servo test on USB to identify the white wires, then wire everything.
4. Receiver tab: sticks move the right channels. Surfaces move the right way. Angle mode pushes back toward level. Failsafe works.
