# Fasteners for the complete arm

For the final version of the arm: parts from [Base_Ignacio](../Base_Ignacio/), [Arm_Vasil](../Arm_Vasil/) and
[Gripper_Rapha](../Gripper_Rapha/), and **JGB37-520B motors (12 V, 45 RPM, with encoder)**.
The lengths were calculated hole by hole with the parts assembled, and checked by moving the shoulder and the
elbow so that no head or nut collides. Everything is metric; "socket head" = DIN 912.

> **Motor screws:** the face holes of the JGB37 have **only 4 mm of thread**. A longer screw bottoms out before
> it clamps the motor. That is why the shoulder and elbow use M3 × 6 and the base screws carry a washer.

## Shopping list

| Screw | Qty | Nuts / washers | Where |
|---|---|---|---|
| M2 × 16 | 4 | 4 M2 nuts | Limit switches |
| M3 × 6 **countersunk** (DIN 7991) | 12 | — (thread into the motor) | Shoulder and elbow motors |
| M3 × 8 | 6 | 6 M3 washers | Base motor |
| M3 × 12 | 1 | — | `BASE_TAPA_SUP` → `Pieza_Eje_Giro_Base` |
| M3 × 6 set screw (DIN 913) | 1 | — | `Pieza_Eje_Giro_Base` → motor shaft |
| M3 × 16 | 4 | 4 M3 nuts | Gripper → coupling |
| M3 × 20 | 7 | 7 M3 lock nuts | Gripper pivots |
| M4 × 30 **countersunk** (DIN 7991) | 2 | 2 M4 nuts + 2 washers | `Shield 1` + `Paleta 2` |
| M4 × 35 **countersunk** (DIN 7991) | 2 | 2 M4 nuts + 2 washers | `Shield 1` + `Paleta 2` + `SUP` |
| M5 × 16 socket head | 2 | 2 M5 nuts + 4 washers | `Paleta 1` → `SUP` |
| M5 × 30 socket head | 2 | 2 M5 nuts + 2 washers | Forearm lugs → coupling |
| M5 × 30 **low head** (DIN 7984) | 2 | 2 M5 nuts + 2 washers | `Shield 2` → `Brazo Parte 1.1` |
| M5 × 40 socket head | 1 | 1 M5 nut + 1 washer | Tip shaft |
| M6 × 30 socket head | 1 | 1 M6 nut + 1 washer | `Shield 2` → `Brazo Parte 1.1` |
| Zip ties, 3–4 mm | 2 | — | Potentiometers |
| Chipboard screw Ø4 × 35 (16 mm board) or Ø4 × 40 (19 mm board or thicker) | 4 | 4 M4 washers | Base → chipboard, through the spacer |
| Ø3 × 12 wood screw (or adhesive standoffs) | 8–12 | — | Arduino and drivers → board |

Also: the screws supplied with the MG90S servo and with the limit switches.

## Where each one goes

### Base
| Joint | Screws | Notes |
|---|---|---|
| Base motor → roof of the `BASE_TAPA_INF` tower | 6 × M3 × 8 + washer | From above the roof (4 mm), before fitting `Pieza_Eje_Giro_Base`. With the washer they enter 3.5 mm into the motor. Cables facing down |
| 2 limit switches → inner ledges of `BASE_TAPA_INF` | 4 × M2 × 16 + nut | Each switch (20 × 10 × 6.5 micro switch, holes 9.5 mm apart) sits between the two ledges on its side. The tab of `BASE_TAPA_SUP` triggers them |
| `Pieza_Eje_Giro_Base` → motor shaft | 1 M3 × 6 set screw | In the side hole, against the flat of the D shaft |
| `BASE_TAPA_SUP` → `Pieza_Eje_Giro_Base` | 1 × M3 × 12 | From above, through the central hole of the disc (recessed head). Ties the cover to the shaft so it cannot tip. Do not force it |
| `BASE_TAPA_SUP` on `BASE_TAPA_INF` | — | Rests and rotates |
| `BASE_TAPA_INF` + `Base_suplemento_15mm` → chipboard | 4 Ø4 wood screws + washer | Through the 4 lugs of the base (4.7 mm holes) and the 4 holes of the spacer: 25 mm of plastic. Ø4 × 35 enters 10 mm into the board and does not come through a 16 mm board; Ø4 × 40 enters 15 mm, for boards of 19 mm or more. Alternative: 4 × M4 through bolts with washer and nut underneath (25 mm + board thickness + 8 mm). The motor cables leave through the cable exit of the spacer |

### Shoulder
| Joint | Screws | Notes |
|---|---|---|
| Shoulder motor → `Shield 1` | 6 × **M3 × 6 countersunk** | Head on the inner face of `Shield 1` (flush), motor shaft facing inwards |
| `Paleta 1` → right wall of `BASE_TAPA_SUP` | 2 × M5 × 16 + washer + nut | Head outside the plate, nut inside the wall |
| `Shield 1` + spacer + `Paleta 2` + left wall of `SUP` (2 lower holes) | 2 × **M4 × 35 countersunk** + nut | Head in the countersink on the outer face of `Shield 1`, nut inside the wall of `SUP` |
| `Shield 1` + spacer + `Paleta 2` (rear hole, next to the motor cradle) | 1 × **M4 × 30 countersunk** + nut | Head in the countersink of `Shield 1`, nut on the inner face of `Paleta 2` |
| `Shield 1` + spacer + `Paleta 2` (upper hole) | 1 × **M4 × 30 countersunk** + nut, **reversed** | Head **from the inside**, in the countersink of `Paleta 2`, nut outside `Shield 1`. There the plate is 0.15 mm from `Brazo Parte 1.1`: a nut on the inside would collide when the arm leans forward more than ~55° |
| Shoulder potentiometer | 1 zip tie | Inside its sleeve, in the half-housing of `Shield 1` |
| Gear ring, pinion and clip | — | The gear ring fits on the flats of `Eje Parte 1`, the pinion on the motor shaft and the clip snaps on |

### Upper arm and elbow
| Joint | Screws | Notes |
|---|---|---|
| Elbow motor → flat area of `Shield 2` | 6 × **M3 × 6 countersunk** | Head on the inner face of `Shield 2` (recessed seat), shaft through the new Ø15 hole |
| `Shield 2` + side spacer + `Brazo Parte 1.1` (lugs) | 2 × **M5 × 30 low head** + washer + nut | Head **inside** the arm and nut outside `Shield 2`. Nut and washer end ~5 mm from the elbow motor |
| `Shield 2` + central spacer + `Brazo Parte 1.1` | 1 × M6 × 30 + washer + nut | Head outside `Shield 2` (tight against its wall, 0.5 mm), nut inside the arm |
| Elbow potentiometer | 1 zip tie | Inside its sleeve, in the half-housing of `Shield 2` |
| Elbow gear ring, pinion and clip | — | As in the shoulder, on `Eje Parte 2` |

### Gripper and forearm tip
| Joint | Screws | Notes |
|---|---|---|
| Left gear and 2 links → base plate | 3 × M3 × 20 + lock nut | Tighten without stopping the rotation |
| Jaws → gears and links | 4 × M3 × 20 + lock nut | Same |
| Gripper wall → coupling flange | 4 × M3 × 16 + nut | Nuts in the pockets of the coupling |
| Tip shaft: bushing + 2 plates + back plate | 1 × M5 × 40 + washer + nut | Replaces `Eje Parte 3`. Nut in the pocket of the back plate |
| Lugs of `Brazo Parte 2.2_4` → coupling wings | 2 × M5 × 30 + washer + nut | Nuts in the pockets of the wings |
| MG90S servo → base plate, gear → servo shaft | Those supplied with the servo | |

## Holes that are not needed
- `Brazo Parte 1_1` (75, 0) and `Brazo Parte 2_1` / `2.2_4` (60, 0): facing Ø7.4 holes between the two plates of
  each link, for a through bolt in the original design. The plates are already joined by the shafts and the
  coupling. If used, they need a printed spacer between the plates (36 mm in the upper arm and 21 mm in the
  forearm, not in the repository), and in the forearm the heads limit elbow folding to ~40°.
- Wall of `Shield 2`: 4 Ø3.5 holes (30 × 24 mm rectangle), for M3 if something needs to be fixed there.
- Ø15 hole of `Shield 2` 45 mm from the elbow (original design): not used. The elbow pinion goes in the new hole,
  60 mm away, and the motor gearbox partly covers this one.
