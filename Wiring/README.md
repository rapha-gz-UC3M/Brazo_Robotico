# Prototype wiring · Arduino UNO R3 and DRV8871

[Bench tests](../Documentation/Bench_tests.md) · [Compatible programs](../Software/README.md) · [Report, Figures 5 and 6](../Final_Submission/Robotic_Arm_Report.pdf)

**Status at 18/12/2026.** The arm is out of service for powered tests. Unexpected start-ups, dimming of the
power LED and a probable fault in the elbow module were observed. Support the arm before disconnecting:
without power the shoulder can drop. Never change wires with the power on.

## Pin map of the component test program

Assignments checked in [prueba_componentes.ino](../Software/prueba_componentes/prueba_componentes.ino).
The table describes the normal configuration. During the elbow comparison the shoulder channel was used temporarily.

| Joint | IN1 · PWM | IN2 · direction | Sensor |
|---|---|---|---|
| Base | D5 | D7 | Encoder C1 on D2 and C2 on D4. Limit switch FC1 on A4 and FC2 on D10 |
| Shoulder | D6 | D11 | Potentiometer on A0 |
| Elbow | D3 | A2 | Potentiometer on A1, with 10 µF between A1 and GND |
| Gripper | Signal on D9 | — | MG90S servo |

Planned but not read by the test programs: joystick VRx on A3, gripper bumper on A5 and a joint-select button on D8.

- The limit switches are wired normally closed: common to GND and NC to the pin, with the internal pull-up.
  An open contact or a loose wire reads as pressed. The component test program only reports their state.
- The 3S battery goes through the main switch to POWER + of each module and to Vin of the UNO. Each POWER −
  has its own return to the common ground. The signal GND does not replace the power return.
- M1 and M2 go to the two MOTOR outputs of one driver. Only the base encoder is used: its VCC goes to 5 V
  (never 12 V), GND to ground, C1 to D2 and C2 to D4. On the shoulder and elbow motors, insulate VCC, GND, C1
  and C2 separately. Check the pin names printed on the motor board; wire colours vary.
- According to [Texas Instruments table 1](https://www.ti.com/lit/ds/symlink/drv8871.pdf), both inputs high
  brake the motor and both low leave the bridge free. If a single input loses its high level, the motor can
  start. The electrical brake does not guarantee that the shoulder holds its posture.

## Power and other components

- A 470–1000 µF (≥ 25 V) electrolytic capacitor between +12 V and ground, close to the drivers, absorbs the
  motor current peaks. Stripe (−) to ground. There is no fuse (decision from the design review): check with a
  multimeter that there is no continuity between +12 V and ground before connecting the battery.
- **Potentiometers (B10K):** outer pins to 5 V and GND, **wiper** to A0 (shoulder) or A1 (elbow). Never connect
  the wiper directly to 5 V or GND.
- **MG90S servo:** brown to GND, red to 5 V of the Arduino, orange to D9. A 470 µF (≥ 10 V) capacitor between red
  and brown, next to the connector. The Servo library uses Timer 1, so D9 and D10 cannot output PWM.
- **Cable routing:** one harness with slack at the elbow, the shoulder and the base rotation (~160° between limit
  switches), kept away from the gear rings and pinions, with every wire labelled at both ends.

## Two diagnostic setups

The [encoder reading variant](../Software/prueba_componentes_encoder/README.md) uses A3 and A5 instead of the
joystick and the bumper. Only its compilation and its counter on a PC were verified. The second setup of the
diagram documents the driver comparison made with the original program.

![Elbow encoder and comparison of DRV8871 modules](elbow_encoder_test.png)

[Vector diagram](elbow_encoder_test.svg) · [UNO R3 pinout](https://docs.arduino.cc/resources/pinouts/A000066-full-pinout.pdf)
