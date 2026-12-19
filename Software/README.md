# Arduino software

[Bench tests](../Documentation/Bench_tests.md) · [Prototype pins](../Wiring/README.md) · [3D simulator](../Final_Submission/Robotic_Arm_Simulator.html)

**Status at 18/12/2026.** The motor tests have ended. The elbow module and the shoulder start-up issue remain
unresolved. To review the project without hardware, open the simulator in the submission folder.

The code comments and serial messages are in Spanish.

## Which program goes with each test

| Program | Purpose and scope |
|---|---|
| [prueba_componentes](prueba_componentes/prueba_componentes.ino) | Manual pulses and sensor readings. Used for the bench measurements. No PID or position limits. `x` does not interrupt a pulse in progress |
| [prueba_componentes_encoder](prueba_componentes_encoder/README.md) | Diagnostic of A1 and the elbow encoder on A3/A5. Actuators disabled by default. Compiled, but never loaded on the arm |
| [brazo_prueba_solo_base](brazo_prueba_solo_base/brazo_prueba_solo_base.ino) | Automatic start, homing and travel of the base. No recorded physical result |
| [brazo_prueba_v3_2](brazo_prueba_v3_2/brazo_prueba_v3_2.ino) | Joint PID and automatic self-test. Even with `PRUEBA = 1` it first tries to move the shoulder |
| [brazo_robotico](brazo_robotico/config.h) | Full firmware. Its current configuration uses EN, IN1 and IN2 and is not compatible with the DRV8871 wiring |

## Verification without a board

Compiled on 18/12/2026 for the UNO R3 with Arduino CLI 1.6.0, Arduino AVR Boards 1.8.8 and Servo 1.3.0.
The RAM figure is the global variables reported by the compiler. Compiling does not validate electrical
compatibility or behaviour under load.

| Program | Flash (bytes) | Global RAM (bytes) |
|---|---:|---:|
| `prueba_componentes` | 8 618 | 348 |
| `prueba_componentes_encoder` | 6 722 | 351 |
| `brazo_prueba_solo_base` | 22 842 | 1 034 |
| `brazo_prueba_v3_2` | 23 902 | 1 095 |
| `brazo_robotico` | 30 062 | 1 148 |

To repeat the check from this folder in PowerShell, with Arduino CLI in the PATH and the Servo library installed:

```powershell
foreach ($p in 'prueba_componentes','prueba_componentes_encoder','brazo_prueba_solo_base','brazo_prueba_v3_2','brazo_robotico') {
    arduino-cli compile --fqbn arduino:avr:uno $p
    if ($LASTEXITCODE -ne 0) { throw "Compilation error in $p" }
}
```

## Full firmware (`brazo_robotico`)

The following sections describe the design of `brazo_robotico`, including its commands and start-up conditions.
They are not start-up instructions for the delivered prototype.

| Course requirement | Where it is |
|---|---|
| ≥ 3 DOF, 2 in closed loop with DC motors | Base (encoder), shoulder and elbow (potentiometer): all 3 in closed loop with PID. The gripper is a servo |
| Homing of relative sensors | The base (encoder) searches for limit switch 1 with `HOME` |
| PID with anti-windup, filtered derivative, dead zone | `pid.cpp` |
| Gravity compensation (feedforward) on the shoulder | `robot.cpp` + `CARGA` command |
| CSV log of time / set point / position | `LOG 1`, `ESCALON`, `PWM`, `AUTOTUNE` |
| Ziegler-Nichols tuning | `AUTOTUNE` (relay test) |
| Safety: watchdog, loose potentiometer, PWM 0 at start, limits | `brazo_robotico.ino`, `robot.cpp` (see [Safety](#safety)) |
| No `delay()`, interrupt-driven encoder, EMA filter | `brazo_robotico.ino`, `sensores.cpp` |
| Task: stack cubes from variable positions | `APILAR` |

| File | Purpose |
|---|---|
| `brazo_robotico.ino` | Main program: 100 Hz control loop, serial commands and tasks |
| `config.h` | **Everything that depends on the hardware**: pins, driver type, limits, initial gains, cube size |
| `robot.cpp` | Control loop, homing, safety, tests (step, open loop, autotune), logging, EEPROM |
| `pid.cpp` · `motor.cpp` · `sensores.cpp` | PID, motor driver, encoder, potentiometers and limit switches |
| `cinematica.cpp` | Forward and inverse kinematics (x, y, z ↔ angles) |
| `pinza.cpp` · `tareas.cpp` · `comandos.cpp` | Gripper (mm → servo), pick / place / stack, command interpreter |

<details>
<summary>Reference for the earlier design with EN drivers · not directly compatible with the prototype</summary>

### Loading the program

1. Install **Arduino IDE 2**. The `Servo` and `EEPROM` libraries come with it.
2. Open `brazo_robotico/brazo_robotico.ino`. The folder must have the same name as the `.ino` file.
3. Board **Arduino UNO**, select the COM port and **Upload**. It uses ~30 KB of 32 KB (93 %) and 1.2 KB of RAM.
4. Open the **Serial Monitor** at **115200** baud with **Newline** line ending. Type `ESTADO` to see the sensors.

The motors **start switched off**. `HOME` references the base and enables control; `ON` enables it without referencing.
Driver type (`MODO_DRIVER` in `config.h`): `MODO_EN_IN1_IN2` (L298N, TB6612FNG…) or `MODO_PWM_DIR`
(Pololu Dual G2, Cytron MD10C, VNH5019…).

### Commissioning (once, with the arm assembled)

Short motor pushes move the joints: `PWM j 80 300` (joint `j` = 0 base, 1 shoulder, 2 elbow; PWM 80 for 300 ms).

1. **Potentiometers:** shoulder vertical → `CAL 1 0`, then ~45° forward → `CAL 1 45`. Elbow: `CAL 2 90` and
   `CAL 2 135`. Convention: shoulder 0° = vertical, + forward; elbow 0° = straight, + folded forward.
2. **Base encoder:** `PWM 0 60 300`. Anticlockwise seen from above must increase the angle; otherwise `INVENC`.
3. **Motor direction:** `SENTIDO 0`, `SENTIDO 1`, `SENTIDO 2` check and correct each motor (`INV j` by hand).
4. **Limit switch 1 angle:** `HOME`; if the base does not end facing forward, correct `FC1` (default `FC1 -80`).
5. **Gripper:** `PINZA 2` (closed), fit the servo horn with the jaws closed; `PINZA 40` must open 40 mm.
   If it closes instead, `SERVO 135 -1`.
6. **Cube:** `CUBO 40` (side in mm). Then `GUARDAR`.

If something goes wrong the arm stops and prints `!! FALLO: reason`. Fix the cause and type `REARMAR` (or `HOME`).

**Gravity compensation.** With control on and the arm still, `CARGA 1` prints the average PWM needed to hold it
together with `sin(q1)` and `sin(q1+q2)`. Measure `CARGA 1` and `CARGA 2` in two postures with `G 0 0 0`. Model:
shoulder `PWM = −(G1·sin q1 + G2·sin(q1+q2))`, elbow `PWM = −(Gc·sin(q1+q2))`. Solve for G1, G2 and Gc,
then `G G1 G2 Gc` and `GUARDAR`.

**Coordinates** (mm): origin on the base axis at table level, `x` forward, `y` left, `z` up, at the centre of the
jaws. Place cubes between 160 and 300 mm from the base axis, within ±75° of the front, with one face towards the base.

### Serial commands

Case-insensitive. Numbers can be separated by spaces or commas.

| Command | What it does |
|---|---|
| `ESTADO` (or `E`) | Mode, angles, set points, PWM, integrators, gripper position, sensor readings |
| `X` (or `PARO`) · `OFF` | Stop everything and switch off the motors |
| `ON` · `HOME` · `REARMAR` | Enable control · reference the base and enable · clear a fault |
| `J q0 q1 q2 [s]` | Move to those angles (degrees) in `s` seconds (optional) |
| `P x y z [s]` | Move the gripper to the point (mm) in a straight line |
| `JOG j d` | Move joint `j` by `d` degrees |
| `PINZA A` · `PINZA C` · `PINZA mm` | Open · close to the cube size · open to `mm` |
| `CUBO l` | Cube side in mm |
| `COGER x y` · `DEJAR x y n` · `APILAR xp yp x1 y1 ...` | Pick · place at stack level `n` · pick the cubes in order and stack them at (xp, yp), up to 6. `X` cancels |
| `POSE k` · `IR k` | Save the current posture in memory `k` (0-7) · go to it |
| `CAL j ang` | Calibrate the shoulder (1) or elbow (2) potentiometer: twice, at two angles |
| `SENTIDO j` · `INV j` · `INVENC` | Check and correct the motor direction · invert it · invert the encoder |
| `FC1 ang` · `ENC` | Base angle at limit switch 1 · encoder counts |
| `SERVO c s` | Servo value with the gripper closed and direction (+1 / −1) |
| `PID` · `PID j kp ki kd` | Show the gains · change them |
| `PWMMIN j v` | Motor dead zone (minimum PWM that moves it) |
| `G g1 g2 gc` · `CARGA j` | Gravity compensation · measure the PWM that holds the joint |
| `PWM j v ms` | Open loop: fixed PWM for `ms` (logged) |
| `ESCALON j d [ms]` | Step of `d` degrees, logged (default 3000 ms) |
| `AUTOTUNE j [d]` | Relay test with PWM amplitude `d`: Ku, Pu and Ziegler-Nichols gains |
| `LOG 1` · `LOG 0` | Continuous 50 Hz log: `L,t_ms,ref0,q0,u0,ref1,q1,u1,ref2,q2,u2` |
| `GUARDAR` · `DEFECTO` | Save the settings to EEPROM · restore those in `config.h` |

### Safety

- **Starts with PWM 0** and the motors off; nothing moves until `HOME` or `ON`.
- **250 ms watchdog:** if the program hangs, the Arduino resets and the motors stay off.
- **Disconnected potentiometer** (reading outside 8-1015): immediate stop.
- **Software limits** per joint (`LIM_MIN` / `LIM_MAX`): set points are clipped and the motor cannot push past the
  limit or against a pressed limit switch.
- **Stall:** PWM near maximum without moving for 1.5 s → stop.
- **Reversed direction:** if the joint moves against the motor → stop, with a hint to use `SENTIDO j`.
- **Homing:** stops if it hits FC2 instead of FC1, if the base does not move or if it takes more than 15 s.
- **Not reaching:** if a movement has not finished 4 s after the expected time → stop.
- **PWM ramp** (25 per cycle): no sudden current peaks.

Before switching off, leave the arm at rest (`J 0 10 100`) or hold it: without power the shoulder can drop.

</details>

## Notes

- **45 RPM shoulder.** The torque margin depends on the posture. In the final test the shoulder failed to rise
  even near vertical.
- The gains in `config.h` are starting values. They still have to be tuned on the real arm.
- The firmware uses 93 % of the UNO memory, so `AYUDA` only points to this README.
