# What to print

The reference build uses **31 STL files**, plus the limit switch support. Each part is in the folder of its
subsystem: [Base_Ignacio](../Base_Ignacio/), [Arm_Vasil](../Arm_Vasil/) and [Gripper_Rapha](../Gripper_Rapha/).
Alternatives are in the `variants/` subfolder of each one and are not part of the reference build.
File names ending in `_x2`, `_x3` or `_x4` already contain that many copies.

**Exceptions and variants**

- All reference files are in mm. The variant [Shield_2_motor_holes_inches.stl](../Arm_Vasil/variants/Shield_2_motor_holes_inches.stl)
  was exported in inches and was not checked in the assembly. Read as mm, it needs a scale factor of 25.4.
  Do not use it in place of `Shield_2_placa.stl` without checking it.
- The [elbow plate with cradle](../Arm_Vasil/variants/Shield_2_placa_con_cuna.stl) is an alternative to the flat
  plate of the reference build. It was checked in CAD but never fitted on the real arm.
- The [Ø4.6](../Gripper_Rapha/variants/gear_right_hole4_6.stl) and [Ø4.4](../Gripper_Rapha/variants/gear_right_hole4_4.stl)
  gears are alternatives to the Ø4.9 one, which slipped on the servo during the tests. Neither has been verified.
- `BASE_TAPA_INF.stl` matches the documented assembly. [Ignacio's revision](../Base_Ignacio/variants/BASE_TAPA_INF_Ignacio_revision.stl)
  includes later changes; the [limit switch support](../Base_Ignacio/SOPORTE_MICRO.stl) is a separate part.

General settings: PLA, 0.4 mm nozzle, 3–4 perimeters, elephant-foot compensation on.
The bed must be at least **220 mm** long (the `Brazo_Parte_1` plates are 217.5 mm and the two gear rings 198 mm).

"Origin" column: **Vasil / Ignacio** = their part unchanged, **modified** = changed copy of their part,
**new** = part that did not exist. What was changed and why is explained in [Assembly](../Assembly/README.md).

## Base_Ignacio (5 files + `SOPORTE_MICRO`)

| File | Origin | Supports | Infill | Notes |
|---|---|---|---|---|
| `BASE_TAPA_INF` | Ignacio | **Yes**, few | 15–20 % | Only under the 4 limit switch ledges and the bridge of the motor tower |
| `BASE_TAPA_SUP_cuerpo` | modified | **Yes**, tree supports from the bed only | 20–25 % | Only under the disc. Central hole for the M3 that joins it to the shaft part |
| `BASE_TAPA_SUP_pestana` | modified | No | 100 % | Glued under the disc of `SUP` with epoxy (it fits in a slot). Triggers the limit switches |
| `Pieza_Eje_Giro_Base` | modified | No | 100 % | D-shaped hole for the motor shaft, side set screw and hole for the M3 of `SUP` |
| `Base_suplemento_15mm` | new | No | 20 % | Frame under `BASE_TAPA_INF` so that the motor encoder does not touch the table. Has a cable exit |

## Arm_Vasil (16 files)

| File | Origin | Supports | Infill | Notes |
|---|---|---|---|---|
| `Brazo_Parte_1_1` | modified | No | 30–40 % | Elbow hole enlarged to Ø14.2 |
| `Brazo_Parte_1.1` | modified | No | 30–40 % | Elbow hole Ø14.2 and Ø8 relief in front of the elbow motor shaft |
| `Brazo_Parte_2_1`, `Brazo_Parte_2.2_4` | Vasil | No | 30–40 % | Forearm |
| `Paleta_1` | modified | No | 30 % | Ø14.2 hole and 0.4 mm recess where the clip sits |
| `Paleta_2` | modified | No | 30 % | Ø14.2 hole and countersink for the M4 fitted the other way round |
| `Shield_1_placa` | modified | No | 30 % | Cradle for the shoulder motor (Ø37.6) and 6 M3 countersinks to screw it |
| `Shield_1_separadores_x4` | modified | No | 100 % | 4 tubes between `Shield 1` and `Paleta 2` |
| `Shield_2_placa` | modified | No | 30 % | Flat area for the elbow motor, Ø15 hole for its shaft and 6 M3 countersinks |
| `Shield_2_separadores_x3` | modified | No | 100 % | 3 tubes between `Shield 2` and `Brazo Parte 1.1` |
| `Eje_Parte_1` | Vasil | **Yes**, at the two steps (~5 mm) | 100 % | Upright. 5–10 °C hotter so that the layers bond well |
| `Eje_Parte_2` | Vasil | **Yes**, at the steps | 100 % | Upright. The hole at the end (with a rib) holds the elbow potentiometer |
| `Corona_30_dientes_x2` | modified | No | 40 %, 5 perimeters | Both gear rings (shoulder and elbow). 0.12–0.16 mm layers. Flat-sided hole with a little more clearance |
| `Pinon_10_dientes_x2` | modified | No | 100 % | Both pinions. 0.12–0.16 mm layers. D hole 6.15 × 5.65 and recess for the motor boss (facing up) |
| `Sujetador_de_eje_x2` | Vasil | No | 100 % | 2 shaft clips. Better in PETG; print one or two spares |
| `Manguito_potenciometro_x2` | new | No | 100 % | 2 sleeves that centre the potentiometers in their half-housing |

**Not printed:** `Eje Parte 3` and its clip (the gripper bushing goes at the tip), or the original gear ring,
pinion, plates, shields and `BASE_TAPA_SUP`: the versions in this repository replace them.

## Gripper_Rapha (10 files + 2 variants)

| File | Supports | Infill | Notes |
|---|---|---|---|
| `acople_punta` | **Yes**, under the wings and the block | ≥ 40 %, 4 perimeters | Flange on the bed |
| `casquillo_punta` | No | 100 % | Collar on the bed |
| `contraplaca_acople` | No | 50 % | |
| `base_plate` | No (only some small bridges) | 30 % | |
| `gear_left`, `gear_right` | No | 100 % | |
| `variants/gear_right_hole4_6`, `variants/gear_right_hole4_4` | No | 100 % | Same as `gear_right` with the servo hole at Ø4.6 and Ø4.4 (the original Ø4.9 lets the spline slip). Press-fit so that the spline cuts into the plastic, plus the central servo screw. Try 4.6 first; if it is loose, 4.4 |
| `arm_left`, `arm_right` | No | 100 % | |
| `jaw_left`, `jaw_right` | No | 40 % | Better grip with rubber, TPU or anti-slip tape |

## Recommended order

1. Small parts that fit a bought component, to tune tolerances:
   - `Pieza_Eje_Giro_Base` and the pinions: try them on the motor shaft.
   - A clip: try it in the groove of a shaft.
   - If they are tight, enable hole compensation (+0.1 mm) in the slicer.
2. Shafts, arm plates, shields and gripper.
3. The large parts (`BASE_TAPA_INF`, `BASE_TAPA_SUP_cuerpo`, the spacer and the gear rings), with the tolerances already tuned.
