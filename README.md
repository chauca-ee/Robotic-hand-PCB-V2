# Robotic Hand PCB (v2)

Custom control board for a humanoid robotic hand. An ESP32 sends commands over I2C to a PCA9685 servo driver that moves five finger servos (thumb, index, middle, ring, pinky). The board runs from a single Li-ion cell with onboard USB-C charging.

> **Status:** Schematic complete. PCB layout in progress: all 32 footprints are placed, routing and board outline are not done yet.

## Features

- ESP32-DevKitC-32E as the main controller
- PCA9685 16-channel I2C PWM driver, 5 channels used for the fingers
- USB-C input with a TP4056 Li-ion charger (charging and standby LEDs)
- MT3608 boost converter to make the servo supply rail (`SERVO_6V`)
- AMS1117-3.3 regulator for the 3.3 V logic rail
- JST-PH battery connector
- 3-pin headers for each finger servo (signal, power, ground)

## Power chain

```
USB-C (VBUS) -> TP4056 charger -> Li-ion battery (+BATT)
+BATT -> MT3608 boost + 1N5822 diode + 4.7 uH inductor -> SERVO_6V (servos)
VBUS / +BATT -> AMS1117-3.3 -> 3.3 V logic
```

## Signal chain

```
ESP32 (I2C_SDA, I2C_SCL) -> PCA9685 -> Thumb, Index, Middle, Ring, Pinky servo headers
```

I2C pull-ups are 4.7 kOhm (R14, R15).

## Bill of materials (from the schematic)

| Ref | Part | Notes |
|-----|------|-------|
| U11 | PCA9685PW | I2C 16-channel PWM driver, TSSOP-28 |
| U12 | ESP32-DevKitC-32E | Dev board module |
| U13 | AMS1117-3.3 | 3.3 V regulator, SOT-223 |
| U14 | MT3608 | Boost converter, SOT-23-6 |
| U15 | TP4056 | Li-ion charger, ESOP-8 |
| J5 | USB-C receptacle | Molex 105450-0101 |
| Battery_connector1 | JST PH 2-pin | Battery |
| thumb3, J_INDEX3, middle3, Ring3, pinky3 | 1x03 header, 2.54 mm | Servo connectors |
| D7 | 1N5822 | Boost output diode |
| D8, D9 | 5 mm LED | Charge / standby indicators |
| L3 | 4.7 uH inductor | Boost converter |
| C7-C10 | Electrolytic capacitors (22 uF, 10 uF) | Bulk and regulator caps |
| R8-R33 | Resistors (1k, 4.7k, 5.1k, 10k, 91k) | Pull-ups, CC resistors, feedback, LED limits |

## Files

| File | What it is |
|------|------------|
| `better PCB design.kicad_pro` | KiCad project |
| `better PCB design.kicad_sch` | Schematic |
| `better PCB design.kicad_pcb` | PCB layout (placed, not routed) |
| `better PCB design.kicad_prl` | Local project settings |

Built with KiCad 9.0.

## Firmware

The ESP32 listens on serial (115200 baud) for one line of five angles, one per finger, and moves the servos through the PCA9685.

```
90 45 45 45 45
```

Needs the **Adafruit PWM Servo Driver** library.

| Folder | What it is |
|--------|------------|
| `firmware/hand_controller/` | Current version. Reads a full line, ignores bad lines, clamps angles to 0-180 |
| `firmware/hand_controller_original/` | The first working version, kept for reference |

Channels are assumed to be thumb, index, middle, ring, pinky on PCA9685 channels 0-4. Check this against how your servos are plugged in and edit `FINGER_CHANNEL` if needed. `SERVOMIN` and `SERVOMAX` may also need tuning for your servos.

## Roadmap

- [ ] Draw the board outline
- [ ] Route all nets and pour ground
- [ ] Run DRC and fix errors
- [x] Firmware: ESP32 code to drive the fingers through the PCA9685 (needs testing on the new board)
- [ ] Order a prototype board and test
- [ ] Add photos of the assembled hand

## Author

Jeff (jeffs_mods), EET student at NYC College of Technology.
