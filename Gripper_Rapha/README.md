# Gripper: MG90S servo gripper, ×1.5 scale

Parallel-jaw gripper driven by an **MG90S** servo, fixed **with no degree of freedom** to the tip of Vasil's
forearm, which is made of **two parallel plates**: `Brazo Parte 2_1` and `Brazo Parte 2.2_4`.
Everything is at **×1.5 scale**, except what fits purchased parts (servo and screws), which is at real size.
The parts to print are in this folder, and the gear variants in [variants](variants/).

**Physical result at 18/12/2026.** The servo slipped inside `gear_right`. The
[Ø4.6 mm](variants/gear_right_hole4_6.stl) and [Ø4.4 mm](variants/gear_right_hole4_4.stl) variants
were not validated. The geometric openings in this guide do not prove that a cube can be grasped.

![Mounting on the forearm](images/forearm_mounting.png)

## Contents

| Item | Contents |
|---|---|
| `*.stl` | The 10 parts of the gripper and its coupling, in mm and oriented for printing |
| `variants/` | `gear_right` with the servo hole at Ø4.6 and Ø4.4 mm |
| `images/` | Views of the assembly |

## Interface with Vasil's forearm

Coordinates of Vasil's parts, in mm (elbow at x = 0, tip at x = 150; z is the joint axis):

| | Plate A: `Brazo Parte 2_1` | Plate B: `Brazo Parte 2.2_4` |
|---|---|---|
| Thickness | 7.5 mm (z from −27 to −19.5) | 7.5 mm (z from −7.5 to 0) |
| Tip (x = 150) | Ø15 hole + Ø24 × 4.5 countersink on the face towards B | Ø15 hole + Ø24 × 4.5 countersink on the face towards A |
| Extra | — | two lugs with Ø6 holes at (138, ±26.2), 3 mm thick (z from −3 to 0) |

There is a **12 mm gap** between the two plates (z from −19.5 to −7.5), which sets the thickness of the central
block of the coupling.

## The coupling

- **Central block** 11.7 mm thick that fits in the gap between the two plates (0.15 mm clearance per side).
- **Lips** that wrap the edges of both plates and stop against the round end. They prevent rotation and
  centre the coupling.
- **Wings** under the two lugs of plate B, bolted with M5 through the Ø6 holes. They lock the rotation about
  the tip axis.
- **Collared bushing** that fills the Ø15 holes of both plates and the block. An **M5 bolt** goes through
  everything and clamps against the **back plate** under plate A.
- **Flange** with 4 × M3 for the gripper wall. The gripper stays aligned with the forearm, centred between the
  two plates, and the jaws open along the joint axis (horizontally).

The coupling is fitted by **sliding it from the tip** towards the elbow, with the block between the plates and
the wings passing under the lugs. That is why nothing can sit between the plates near the tip (`Eje Parte 3` is not used).

## Assembly

1. Servo on the base plate with its self-tapping screws; `gear_right` on the spline with the servo screw.
2. Left gear and links to the plate, and jaws to gears and links, with M3 × 20 and lock nuts
   (tighten without stopping the rotation).
3. Gripper wall to the coupling flange with 4 × M3 × 16 (nuts in the pockets at the back).
4. Slide the coupling over the forearm tip until it stops against the round end.
5. Bushing from outside through plate B, through the block and plate A. Back plate under plate A.
   **M5 × 40** bolt from the bushing collar, with the nut in the pocket of the back plate.
6. Two **M5 × 30** bolts through the lugs of plate B, with the nuts in the pockets of the wings.

## Mechanism data

- Parallelogram: crank and link of 45 mm between pivots; the jaws do not rotate.
- 32-tooth gears (sector), 33 mm between centres, module ≈ 1.03.
- Gap between jaws versus servo rotation: 2.3 mm (0°), ~47 mm (30°), ~66 mm (45°), ~80 mm (60°), ~92 mm
  (90°). No collisions from 0° to 90°.
- Estimated force with the MG90S (1.8–2.2 kg·cm): ~2–2.4 N per jaw, for objects of ~100–150 g.
- The jaws end ~160 mm beyond the forearm tip axis.
- Weight: gripper + coupling, bushing and back plate ~90–100 g in PLA (40 % infill) + servo 13.4 g + screws
  ~20 g. This is what the elbow motor has to hold.
- The servo runs at 5 V without a separate converter (decision from the design review), from the Arduino 5 V pin,
  with a 470 µF capacitor next to the connector and a common ground.

## To confirm during assembly

- The 12 mm gap between the two forearm plates.
- The height of the MG90S spline relative to its mounting tabs was taken from the original design; if the gear
  sits loose or high, correct it with a washer.

## Origin and licence

| What | Source | Licence |
|---|---|---|
| Gripper | *Servo Gripper Arm for SG90/MG90S*, SuperbTech – [thing:5149951](https://www.thingiverse.com/thing:5149951) | CC BY (credit the author) |
