# Complete arm assembly

[STL model](arm_assembly.stl) · [Exploded views](exploded_views/Exploded_views.pdf) · [Placed parts](placed_parts/) · [Bench tests](../Documentation/Bench_tests.md)

The assembly describes the design geometry. The interference, opening and torque checks below are calculations
or reviews of the model. The physical tests are documented separately. The integrated base predates
[Ignacio's revision](../Base_Ignacio/variants/BASE_TAPA_INF_Ignacio_revision.stl).

Base (Ignacio) + arm (Vasil) + gripper (Raphael), with the final parts from [Base_Ignacio](../Base_Ignacio/),
[Arm_Vasil](../Arm_Vasil/) and [Gripper_Rapha](../Gripper_Rapha/) and the purchased motors:
**JGB37-520B, 12 V, 45 RPM, with encoder**. The parts that had to change for the integration are explained below.

![Complete arm](images/arm_iso.png)

## Files

| File | What it is |
|---|---|
| `arm_assembly.stl` | The 34 parts assembled in a single STL, in mm. This is the one to import into Solid Edge |
| `JGB37_motors_reference.stl` | The 3 motors (with encoder, 26.5 mm gearbox) in place. **Not printed** |
| `placed_parts/` | Each part on its own, already in position, to import them one by one |
| `images/` | Views of the arm |
| [`exploded_views/`](exploded_views/Exploded_views.pdf) | **Exploded views** of each subassembly (base, gripper, forearm, upper arm, elbow, shoulder and the whole arm), with every part numbered and its screws. All together in `Exploded_views.pdf`. The labels are in Spanish |

Frame: origin on the base rotation axis, at the height of the step of `BASE_TAPA_INF`; Y up; X along the shoulder
and elbow axes. Pose: that of the original BR3E arm (upper arm leaning 19° forward, elbow at ~70°, base at 0°).

## How each joint moves

| Joint | Motor | Transmission | Position sensor |
|---|---|---|---|
| Base | JGB37 under the roof of the `BASE_TAPA_INF` tower, face-mounted | Direct: `Pieza_Eje_Giro_Base` on the shaft, joined to `BASE_TAPA_SUP` with an M3 | Encoder and limit switches |
| Shoulder | JGB37 in the cradle of `Shield 1`, face-mounted | 10-tooth pinion + 30-tooth gear ring, 60 mm between axes: 3:1 | Potentiometer on `Eje Parte 1` |
| Elbow | JGB37 on the flat area of `Shield 2`, face-mounted | Same gear pair: 3:1. The gear ring sits on the flats of `Eje Parte 2` | Potentiometer on `Eje Parte 2` |
| Gripper | MG90S servo | Gripper gears and parallelogram | — |

## The motors: JGB37-520B, 12 V, 45 RPM, with encoder

Dimensions from the seller's data sheet (reference only; measure one before assembling):

| | |
|---|---|
| Gearbox | Ø37 × 26.5 mm (45 RPM version, 1:131 reduction) |
| Motor + encoder | Ø32–33 × 22.7 + 11.75 mm, with the 6-pin connector (~7 mm) and the cables behind |
| Shaft | Ø6 D shaft (flat at 5.5), ~15.5 mm long, **7 mm** off the gearbox centre |
| Boss around the shaft | **Ø12 × 6 mm** |
| Face screws | 6 × M3 on a Ø31 circle, with **only 4 mm of thread** |
| Cables | 2 for the motor (to the driver), 2 for the encoder supply (3.3–5 V and GND) and 2 A/B signals. Without the encoders only the 2 motor wires are needed |

**Torque.** At 12 V, the 45 RPM version gives ~2.7 kg·cm rated (10.8 kg·cm stall). What each joint needs,
estimated with PLA, the arm horizontal and stretched out and 100 g in the gripper:

| Joint | Torque at the joint | Torque needed at the motor | With 45 RPM |
|---|---|---|---|
| Base | Friction only | Low | **Fine.** Turns at ~45 RPM unloaded: limit the PWM in the code |
| Elbow | ~6 kg·cm | ~2.5 kg·cm (3:1) | **Tight.** Enough if the gripper carries no more than ~100 g |
| Shoulder | ~14 kg·cm | ~6 kg·cm (3:1) | **Not enough with the arm stretched out.** Gives ~8 kg·cm at the joint: holds the arm near vertical, but stalls or drops when leaning stretched out more than ~35° |

If the shoulder falls short there are two solutions. The first is to replace only that motor with the **12 RPM**
version (9.1 kg·cm): the same motor with a 29 mm gearbox, which fits the same cradle and has already been checked.
The second is a spring or counterweight that balances the weight of the arm. Without power the gearbox lets the
arm drop slowly: park it at rest before switching off.

## What was changed from Vasil's and Ignacio's parts

| # | Problem in the original design | Solution |
|---|---|---|
| 1 | **The elbow had no motor.** `Shield 2` had no room or screws for a JGB37 | Second 30-tooth gear ring + 10-tooth pinion, as in the shoulder (confirmed by Vasil). The motor is screwed to the flat area of `Shield 2`, with its shaft 60 mm from the elbow (new Ø15 hole) |
| 2 | **The base could tip over.** With the arm stretched out it applies ~1.4 N·m about the edge and the weight only holds ~0.6 N·m; `BASE_TAPA_SUP` was only resting | Taller `Pieza_Eje_Giro_Base`, with a set screw on the shaft, and an M3 from above joining it to `BASE_TAPA_SUP` |
| 3 | **The shoulder cradle did not fit the JGB37:** Ø35.5 against the Ø37 gearbox, centred 8.1 mm away instead of 7, no screws | `Shield 1` with a Ø37.6 cradle, 7 mm from the pinion axis, and 6 M3 countersinks on Ø31 |
| 4 | **The Ø12 × 6 motor boss** goes through the shield plate and hit the pinion; in the base it hit `Pieza_Eje_Giro_Base` | Pinions with a Ø12.8 × 3 mm recess. `Pieza_Eje_Giro_Base` 4 mm shorter at the bottom |
| 5 | **Encoder:** the base motor connector was ~6 mm above the table | `Base_suplemento_15mm` under `BASE_TAPA_INF` (~21 mm left) |
| 6 | **Play in the journals:** Ø13.5 in Ø15 holes (several mm of play at the gripper) | Holes reduced to Ø14.2 in both plates and in `Brazo Parte 1_1` and `1.1` |
| 7 | `Paleta 1` had no clearance between the arm and the shoulder clip (4.50 mm for 4.5) | 0.4 mm recess where the clip sits |
| 8 | Pinion D hole at 6.0 × 5.5, no clearance for the motor shaft | D hole at 6.15 × 5.65 |
| 9 | The gear ring was very tight on the shaft (0.06 mm) | Flat-sided hole at 8.6 × 13.9 |
| 10 | A nut of `Paleta 2` hit the arm when leaning forward more than ~55° | Countersink in `Paleta 2` to fit that M4 the other way round |
| 11 | The potentiometers wobbled in the half-housing (Ø23 for a Ø16–17 body) | Split sleeves that centre them |
| 12 | `BASE_TAPA_SUP` and the shields could not be printed (overhanging tab, spacers attached) | Separate tab with a peg, and loose spacers |
| 13 | `Eje Parte 3` hit the gripper | Not used: the gripper bushing goes at the tip |

## Checks

- **Interferences:** none between printed parts or with the motors. Only the intended fits touch: each motor
  shaft inside its D hole.
- **Motors:** the boss clears the pinion (0.6 mm at the shoulder and 2 mm at the elbow) and `Pieza_Eje_Giro_Base`
  (2.3 mm). The face screws enter 3–3.5 mm into the motor. With the spacer, the base connector is 21 mm above the
  table.
- **Gears:** both pairs are 60.0 mm apart and turn without touching. The elbow pinion is 2.8 mm from the
  `Shield 2` spacers.
- **Range of motion** (in 10° steps, without cables):
  - Shoulder: from ~90° back (arm horizontal) to ~80° forward, measured from vertical. Beyond that, `Shield 2`
    hits `Shield 1` going forward, and the arm touches `BASE_TAPA_SUP` going back. The elbow motor never
    collides before the arm itself.
  - Elbow: free except when fully folded (less than ~25° between upper arm and forearm).
  - Base: rotates freely.
- **Gripper:** no collisions with the forearm, and the jaws open from 2.3 to ~92 mm (see the [gripper](../Gripper_Rapha/README.md)).
- **Printing:** all printable parts are closed solids.

### Stack along the shoulder axis (mm)

`Shield 1` → 0.65 → gear ring (13.5) → 0.85 → `Paleta 2` (4.5) → 0.15 → `Brazo Parte 1.1` (7.5) → 27 gap →
`Brazo Parte 1_1` (7.5) → 0.05 → `Paleta 1` (4.5, with the 0.4 recess) → 0.4 → clip

### Shafts and holes

| Shaft | Part | Fit | Radial clearance |
|---|---|---|---|
| Shoulder (`Eje Parte 1`) | `Brazo Parte 1_1` and `1.1` | D shaft 22.4 × 13.5 in D hole 23.4 × 14.4 | 0.21–0.23 mm |
| | `Paleta 1` and `Paleta 2` | Ø13.5 journal in Ø14.2 hole (rotates here) | 0.35 mm |
| | Gear ring | Flats 13.4 × 8.2 in 13.9 × 8.6 hole | 0.2 mm |
| Elbow (`Eje Parte 2`) | `Brazo Parte 2_1` and `2.2_4` | D shaft in D hole | 0.20–0.23 mm |
| | `Brazo Parte 1_1` and `1.1` | Ø13.4–13.5 journal in Ø14.2 hole (rotates here) | 0.35–0.4 mm |
| | Gear ring | As in the shoulder | 0.2 mm |
| Motors | Pinions and `Pieza_Eje_Giro_Base` | Ø6 D 5.5 shaft in D 6.15 × 5.65 hole | 0.075 mm |
| Base | `BASE_TAPA_SUP` in `BASE_TAPA_INF` | Ø133.4 skirt in Ø135 seat | 0.8 mm |

## Notes

- All parts in the repository are in mm, except the variant `Shield_2_motor_holes_inches`.
- The part names come from the original CAD files and are kept in Spanish so that they match the report and the simulator.
