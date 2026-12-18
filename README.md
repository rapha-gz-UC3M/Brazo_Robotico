# Three-axis robotic arm

**Robot Control Architectures · Universidad Carlos III de Madrid · 2026–27**

[Project report](Entrega_final/Robotic_Arm_Report.pdf) · [Hardware video](Entrega_final/Video_Robotic_Arm.mp4) · [3D simulator](Entrega_final/Robotic_Arm_Simulator.html) · [Simulation video](Entrega_final/Video_Simulator.mp4) · [Bill of materials](Entrega_final/Inventario_Brazo_Robótico.xlsx)

<img align="right" width="270" src="Gripper_Rapha/ENSAMBLAJE/imagenes/brazo_lateral.png" alt="Side view of the assembled arm with the geared shoulder, elbow and parallel gripper">

The arm uses three 12 V DC gearmotors, an Arduino UNO and a servo gripper. The task is to pick up cardboard cubes from different positions and stack them. The printed links measure 180 mm from shoulder to elbow and 300 mm from elbow to jaw centre.

The [interactive simulator](Entrega_final/Robotic_Arm_Simulator.html) shows the arm, its workspace and the stacking sequence. Download the HTML file and open it locally in a browser. The simulation requires no connection to the prototype.

**Team** · Vasil Ivanov, Ignacio González and Raphael García Zapata

<br clear="right">

## Results at handover · 18 December 2026

| Evidence | Result | Where to look |
|---|---|---|
| Physical prototype | The video captures an earlier movement demonstration. In the final bench test the elbow motor turned with the shoulder driver and failed with its own module. | [Hardware video](Entrega_final/Video_Robotic_Arm.mp4) and report §§8–9 |
| Firmware simulation | The controller model completed a three-cube stack in 78.5 s. The step-response metrics are simulated. | [Control model](Gripper_Rapha/SOFTWARE/simulacion/) and report §§5–6 |
| Browser simulation | Explore joint motion, pick and place, stacking and the PID lab independently of the physical arm. | [Demonstration](Entrega_final/Video_Simulator.mp4) and report §7 |
| Hardware limitations | The shoulder moved unexpectedly, the elbow driver remains suspect and the gripper coupling slipped. Physical stacking was not demonstrated. | [Bench notes](Gripper_Rapha/ENSAYOS.md) and report §11 |

> **Hardware testing has stopped.** The shoulder can drop when power is removed. Some test sketches move joints at startup and older sketches use different pins. Use the simulator for review. See the [firmware guide](Gripper_Rapha/SOFTWARE/README.md) before considering any hardware work.

## Repository guide

| Area | Contents |
|---|---|
| [Final submission](Entrega_final/README.md) | Report, simulator, two videos and purchase inventory |
| [Arm design](Arm_Vasil/) · [Base design](Base_Ignacio/) | Original CAD files from Vasil and Ignacio |
| [Mechanical integration](Gripper_Rapha/README.md) | [Complete assembly](Gripper_Rapha/ENSAMBLAJE/ensamblaje_brazo.stl), [exploded views](Gripper_Rapha/ENSAMBLAJE/explosionados/Explosionados_brazo_robotico.pdf), [gripper](Gripper_Rapha/GRIPPER/README.md) and [printing guide](Gripper_Rapha/IMPRIMIR/README.md) |
| [Electronics](Gripper_Rapha/CABLEADO/README.md) | DRV8871 pin assignments, sensor connections and diagnostics |
| [Software](Gripper_Rapha/SOFTWARE/README.md) | [Arduino controller](Gripper_Rapha/SOFTWARE/brazo_robotico/), [component tests](Gripper_Rapha/SOFTWARE/prueba_componentes/), [PC tools](Gripper_Rapha/SOFTWARE/pc/) and [firmware simulation](Gripper_Rapha/SOFTWARE/simulacion/) |

The report and submission guide are in English. The workshop notes and source comments are in Spanish.
