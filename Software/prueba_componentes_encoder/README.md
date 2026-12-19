# Elbow diagnostic · Arduino UNO R3

The elbow motor turned with the shoulder driver. What remains is to tell apart the elbow module, its
connections and its power supply. The encoder reports the motor rotation; the DRV8871 is still needed to drive it.

![Encoder test and comparison of the two drivers](../../Wiring/elbow_encoder_test.png)

## Comparing modules without changing the rest of the setup

This comparison uses the [original program](../prueba_componentes/prueba_componentes.ino).
The spontaneous shoulder start-up and the LED dimming still have no proven cause. While the supply is
unstable, the connections are loose or the arm is not secured, suspend powered tests. Never connect the
LiPo directly to the motor. Do not rely on `x` to abort a pulse in the original program.

1. Label the shoulder module (H) and the elbow module (C). Photograph the connections.
   Support the arm and clamp the elbow motor with the pinion disengaged from the gear ring. The other two
   motors and the servo stay disconnected. Keep hands and wires out of the way, even at power-on.
2. Use one module at a time, in position H. Keep D6 → IN1, D11 → IN2, the power wires and common ground,
   the same motor and the same short `motor hombro` pulse that already worked. Do not raise the PWM.
   Watch the shaft. The shoulder sensor message is meaningless for an elbow motor that is not geared.
3. Compare H → C → H. Before each change, switch off, disconnect battery and USB and make sure the circuit
   is dead. Move **all** the wires of the module to the matching terminals of the other. Never join their
   outputs. On heating, humming without rotation, dimming or spontaneous rotation, cut the power and stop.
4. If the same motor turns with H, fails with C and turns again with H, the fault follows module C. It can be
   a terminal, a solder joint, a track or the chip. If it turns with both, check the original elbow wiring and
   the supply at that position. If it fails with both, the comparison does not identify the cause.
5. To undo the test, with the power off, restore the wiring in the photo and the original program channels.
   The shoulder uses D6/D11 and the elbow D3/A2. Leave the motors disconnected until the issues are solved.

## Testing the encoder without powering the motors

Use [this copy](prueba_componentes_encoder.ino) with `ACTUADORES = false` (default).
Do not connect the power supply. Insulate the two wires of each motor separately and disconnect the servo.
With everything off, check the encoder labels and that it accepts a 5 V supply and 5 V signals.
If the model is unknown or only accepts 3.3 V, stop. The inputs use the internal pull-ups to 5 V.

| Elbow connection | UNO R3 |
|---|---|
| Encoder VCC and GND | 5 V and GND |
| C1 and C2 | A3 and A5. Remove the joystick and the bumper |
| Potentiometer wiper | A1, keeping the existing capacitor |

The base encoder keeps D2/D4 and the limit switches keep A4/D10. The elbow pins are read with the port C
pin-change interrupt. Do not connect I²C devices to A4/A5 during this test.

Connect only the USB. Select Arduino Uno and open the monitor at 115200 baud with Newline.

- `e` prints one reading. `cero codo` resets the relative counts, the per-channel changes and the jumps.
- `ver` refreshes every 200 ms; send any line to leave. Check that both counters advance when the encoder
  turns. Do not force the gearbox by hand; if the shaft does not turn freely, stop.
- Only one active counter suggests a problem in the other channel. `saltos` counts simultaneous changes of both
  bits, which are discarded because their direction is ambiguous. Zero jumps does not rule out every lost pulse.
- With the pinion disengaged, the potentiometer can stay still while the encoder counts.
  The degrees are relative and estimated for the geared transmission. Assuming 11 cycles per revolution,
  ×4 decoding, a 131 reduction and 3:1 gears gives 17 292 counts per theoretical joint revolution.
  For example, 480 counts would be about 10°. Sign and scale still have to be verified physically.

The zero is lost on reset. This diagnostic does not replace homing, physical limits or the PID.
Manual motor and servo commands are reserved for a build with actuators enabled, after the drivers and
the normal wiring are validated. To undo it, disconnect the supplies, remove C1, C2, VCC and GND of the elbow
encoder, insulate them individually and load the original program.

## References

- [Arduino UNO R3 pinout](https://docs.arduino.cc/resources/pinouts/A000066-full-pinout.pdf)
- [TI DRV8871, table 1](https://www.ti.com/lit/ds/symlink/drv8871.pdf)
- [Bench measurements](../../Documentation/Bench_tests.md)
