# Three-axis robotic arm

**Robot Control Architectures · Universidad Carlos III de Madrid · 2026–27**

[Project report](Final_Submission/Robotic_Arm_Report.pdf) · [Hardware video](Final_Submission/Video_Robotic_Arm.mp4) · [3D simulator](Final_Submission/Robotic_Arm_Simulator.html) · [Simulation video](Final_Submission/Video_Simulator.mp4) · [Bill of materials](Final_Submission/Inventario_Brazo_Robótico.xlsx)

<img align="right" width="270" src="Assembly/images/arm_side.png" alt="Side view of the assembled arm with the geared shoulder, elbow and parallel gripper">

The arm uses three 12 V DC gearmotors, an Arduino UNO and a servo gripper. The task is to pick up cardboard cubes from different positions and stack them. The printed links measure 180 mm from shoulder to elbow and 300 mm from elbow to jaw centre.

The [interactive simulator](Final_Submission/Robotic_Arm_Simulator.html) shows the arm, its workspace and the stacking sequence. Download the HTML file and open it locally in a browser. The simulation requires no connection to the prototype.

**Team** · Vasil Ivanov, Ignacio González and Raphael García Zapata

<br clear="right">

## Results at handover · 18 December 2026

| Evidence | Result | Where to look |
|---|---|---|
| Physical prototype | The video captures an earlier movement demonstration. In the final bench test the elbow motor turned with the shoulder driver and failed with its own module. | [Hardware video](Final_Submission/Video_Robotic_Arm.mp4) and report §§8–9 |
| Firmware simulation | The controller model completed a three-cube stack in 78.5 s. The step-response metrics are simulated. | Report §§5–6 |
| Browser simulation | Explore joint motion, pick and place, stacking and the PID lab independently of the physical arm. | [Demonstration](Final_Submission/Video_Simulator.mp4) and report §7 |
| Hardware limitations | The shoulder moved unexpectedly, the elbow driver remains suspect and the gripper coupling slipped. Physical stacking was not demonstrated. | [Bench tests](Documentation/Bench_tests.md) and report §11 |

> **Hardware testing has stopped.** The shoulder can drop when power is removed. Some test sketches move joints at startup. Use the simulator for review. See the [software guide](Software/README.md) before considering any hardware work.

## Repository guide

| Folder | Contents |
|---|---|
| [Final_Submission](Final_Submission/README.md) | Report, simulator, two videos and purchase inventory |
| [Base_Ignacio](Base_Ignacio/) | Printed parts of the rotating base (STL, mm) |
| [Arm_Vasil](Arm_Vasil/) | Printed parts of the upper arm, forearm, shafts and gears (STL, mm) |
| [Gripper_Rapha](Gripper_Rapha/README.md) | Printed parts of the gripper and its coupling, with design notes |
| [Assembly](Assembly/README.md) | [Complete assembly](Assembly/arm_assembly.stl), placed parts, motors and [exploded views](Assembly/exploded_views/Exploded_views.pdf) |
| [Wiring](Wiring/README.md) | DRV8871 pin assignments, sensor connections and diagnostics |
| [Software](Software/README.md) | [Arduino firmware](Software/brazo_robotico/) and [component test programs](Software/prueba_componentes/) |
| [Documentation](Documentation/) | [Printing guide](Documentation/Printing.md), [fasteners](Documentation/Fasteners.md), [bench tests](Documentation/Bench_tests.md) and the earlier [assembly guide](Documentation/Assembly_guide_Spanish.pdf) (in Spanish) |

Each part folder holds the STL files that were printed. Alternatives that were not part of the reference build are in its `variants/` subfolder. Part and program names keep their original Spanish names so that they match the report, the simulator and the code. The inventory, the exploded-view labels, the code comments and the earlier assembly guide are in Spanish.
