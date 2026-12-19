# Prototype bench tests · 15–18 December 2026

[Report, Sections 8 and 9](../Final_Submission/Robotic_Arm_Report.pdf) · [Wiring](../Wiring/README.md) · [Programs](../Software/README.md)

**End of testing, 18/12/2026.** The elbow motor turned with the shoulder module. It stopped turning when only the module was swapped for the elbow DRV8871. The comparison points to that module, including its terminals and solder joints. No internal fault of the chip was isolated. There is no record of a second check back with the shoulder module.

This sheet gathers multimeter and serial monitor readings noted during the tests. The readings are spot values. No time series of the arm positions was recorded during the [video](../Final_Submission/Video_Robotic_Arm.mp4).

## Elbow comparison

| Check | Observed result | Scope |
|---|---|---|
| Continuity from D3 to IN1, A2 to IN2, GND to POWER − and positive rail to POWER + | 0.2 Ω on each path | Continuity at rest. Does not prove the ability to carry current |
| Elbow motor with its cable, disconnected from the driver | 7.9 Ω between the red and white wires | There was an electrical path |
| Module at rest with the motor disconnected | Both inputs high and 0 V between the outputs | Consistent with the brake state in [TI table 1](https://www.ti.com/lit/ds/symlink/drv8871.pdf). Does not check the outputs while driving |
| Elbow motor on the shoulder channel, D6 and D11 | Turned with the shoulder module, did not turn with the elbow module | Probable fault in the elbow module or its connections |

### UNO signals for the elbow

Measured with [prueba_componentes](../Software/prueba_componentes/prueba_componentes.ino). The table already includes the correction of the D3 and A2 labels made when transcribing the measurements. The D3 value is a multimeter reading of a PWM signal.

| Command | D3 → IN1 | A2 → IN2 |
|---|---:|---:|
| Rest | 5.07 V | 5.09 V |
| +100 for 3000 ms | 1.97 V | −4.3 mV (about 0 V) |
| −100 for 3000 ms | 3.07 V | 5.09 V |

The bridge output voltage under load was not recorded. The three-second pulses were used to observe signals. They are not a motion pattern for the assembled arm.

## Shoulder and power supply

When the battery was connected, the shoulder sometimes dropped forcefully without a command. The symptom appeared when the IN2 wire was touched and persisted after moving that same wire from D12 to D11. After several wires were reseated, the jerks stopped. The power LED dimmed while the wires were handled. No single faulty contact was identified.

| Test | Observation |
|---|---|
| Before swapping the motor terminals | Went down with PWM −20 to −30. Going up needed +130 to +140 depending on the posture |
| After reversing the motor wires | The program detected upward motion with −50 and downward motion with +70. The program threshold is 8 counts of A0 |
| Later test, near vertical | With +100 for 250 ms, A0 dropped by 11 to 14 counts. Two pulses of −100 for 300 ms gave a net change of zero and a hum was heard |
| Power supply | Earlier readings of 5.083 V and 11.6 V on the two lines. No record during the fault |
| Auxiliary GND and shoulder POWER − | 0 Ω between both points. The quality of the power return under load is still untested |

## Sensors and transmission

| Item | Measured or observed | Pending or estimated |
|---|---|---|
| Base | Started turning with +80 clockwise and −20 anticlockwise. After connecting GND, the encoder counted −28 and +24 respectively | 2882 counts per revolution from the nominal ratio. Homing not fully calibrated |
| Limit switches | The FC1 and FC2 wires were swapped | FC1 on A4 still to be reconfirmed after the pin change |
| Shoulder A0 | 500 back, 400 vertical, 200 forward | About 29° back and 59° forward, assuming 300° per 1023 counts |
| Elbow A1 | 150 forward, 650 straight, up to 800 back. Signal jumps and OL readings occurred. Improved with 10 µF | 250–650 was chosen, about 117°. Protection by these limits is not implemented in the manual tests |
| Elbow encoder | The [USB diagnostic](../Software/prueba_componentes_encoder/README.md) compiled for the UNO and its counter passed synthetic tests on a PC | No physical test. The estimate of 17 292 counts per joint revolution assumes ×4 decoding and the 3:1 gears |
| Gripper | The servo spline slips in the Ø4.9 mm gear hole | Ø4.6 and Ø4.4 mm variants not validated |

## What the simulations show

The report records a three-cube stack in 78.5 s in the firmware simulation. The [3D simulator](../Final_Submission/Robotic_Arm_Simulator.html) shows the geometry and the task sequence. Physical stacking, the final PID tuning and a repeatable start-up of the three joints were not verified.
