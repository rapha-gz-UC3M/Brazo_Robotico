# Final submission · Robot Control Architectures

Universidad Carlos III de Madrid · Vasil Ivanov, Ignacio González and Raphael García Zapata

## Review the project

1. **[Read the report](Robotic_Arm_Report.pdf).** The summary and requirements are on printed page 3. Pages 14–16 distinguish the earlier hardware demonstration from the final bench results on 18 December 2026.
2. **[Watch the prototype](Video_Robotic_Arm.mp4).** The recording shows the assembly moving. It contains no synchronised joint log and does not demonstrate a physical grasp or stack.
3. **[Open the simulator](Robotic_Arm_Simulator.html).** Download the HTML file from GitHub and open it in a browser. Try the sliders, then the pick-and-place and stacking sequences. The [simulator video](Video_Simulator.mp4) shows the virtual task without requiring an interactive session.
4. **[Inspect the inventory](Inventario_Brazo_Robótico.xlsx).** The report summarises the team's purchase records in §10. The inventory is in Spanish.

## How to interpret the results

The [firmware simulation](../Gripper_Rapha/SOFTWARE/simulacion/) models motor and sensor behaviour. The browser demo visualises geometry and task execution. Their timings and tracking errors describe different experiments. Neither supplies the missing hardware step-response data.

During the final comparison the same elbow motor turned with the shoulder driver and failed with the elbow driver. This narrows the fault to the module or its connections. It does not identify a failed chip. Powered tests ended with this issue and intermittent shoulder behaviour unresolved.

[Repository guide](../README.md) · [Bench measurements](../Gripper_Rapha/ENSAYOS.md) · [Wiring](../Gripper_Rapha/CABLEADO/README.md) · [Firmware versions](../Gripper_Rapha/SOFTWARE/README.md)
