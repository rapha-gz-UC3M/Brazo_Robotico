# Contexto del proyecto: brazo robótico (UC3M)

Este archivo resume todo lo que se ha decidido y hecho en el proyecto hasta el 8 de diciembre de 2026, para que
cualquier persona del grupo, o su Claude, tenga el mismo contexto que la conversación en la que se preparó. Está
pensado para leerlo entero antes de tocar nada.

> Para Claude: trata este archivo como el punto de partida. Antes de afirmar algo sobre una pieza, un pin o un
> valor, compruébalo en los archivos del repositorio que se citan aquí (por ejemplo `config.h` o `TORNILLERIA.md`),
> porque pueden haber cambiado después de escribir esto. Las reglas del apartado 1 son del grupo y hay que respetarlas.

---

## 1. El grupo, el repositorio y las reglas

- **Asignatura:** trabajo en grupo de un brazo robótico, Grado en Ingeniería Robótica, UC3M (curso 2026-27).
- **Punto de partida:** el modelo "4 Axis Robotic Arm" (Thingiverse 4731883), **escalado ×1,5** por acuerdo del
  grupo. La muñeca del modelo original queda fija: el brazo tiene base, hombro y codo, más una pinza de servo.
- **Reparto:**
  - **Vasil** → brazo (`Arm_Vasil/`, archivos de Solid Edge `.par` y STL modificados).
  - **Ignacio** → base (`Base_Ignacio/`).
  - **Rafa** → pinza (gripper) y su integración, y después también montaje completo, tornillería, electrónica,
    cableado y software (`Gripper_Rapha/`).
- **Reglas que hay que respetar:**
  - **No se modifica nada de `Arm_Vasil/` ni de `Base_Ignacio/`.** Si una pieza suya necesita cambios, se hace
    una copia modificada dentro de `Gripper_Rapha/` (por eso `IMPRIMIR/` tiene versiones adaptadas de sus piezas).
  - Los commits y los push los hace la persona, no Claude, salvo que lo pida explícitamente.
  - No borrar archivos sin preguntar.
- **Ramas:** `main` y `prueba-comandos` (esta última añade `Gripper_Rapha/SOFTWARE/brazo_prueba/`). Si no está
  fusionada en `main`, hay que hacer `git merge prueba-comandos`.

### Estructura de `Gripper_Rapha/`

| Carpeta / archivo | Qué hay |
|---|---|
| `README.md` | Resumen del montaje y tabla de carpetas |
| `IMPRIMIR/` | **Todos los STL a imprimir**, en 3 subcarpetas: `1_base`, `2_brazo`, `3_gripper`, con su `README.md` (relleno, soportes, orden) |
| `ENSAMBLAJE/` | Ensamblaje completo: `piezas_colocadas/` (cada pieza en su sitio), `transformaciones.json`, motores de referencia, imágenes y `explosionados/` (7 vistas explosionadas en PNG y en `Explosionados_brazo_robotico.pdf`) |
| `GRIPPER/` | Diseño de la pinza y notas (peso, servo, apertura) |
| `TORNILLERIA.md` | Lista completa de tornillos, tuercas y arandelas, y para qué es cada uno |
| `CABLEADO/` | Guía de cableado en Markdown y dos esquemas en PNG (**versión antigua: ver apartado 5**) |
| `SOFTWARE/` | Programas del Arduino, herramientas de PC y simulador (apartado 6) |
| `scripts/` | Scripts de Python que generan el ensamblaje y los explosionados |
| `Guía de montaje del brazo robótico.pdf` | Guía de montaje paso a paso con imágenes (exportada de un documento de Rafa; puede estar desactualizada respecto a la tutoría del 10/11) |

---

## 2. Requisitos de la asignatura (de los PDF del curso)

Los apuntes son: *Mechanics and Electronics*, *Hardware Design and BOM*, *Robot Control Architectures*,
*Close Loop PID* y *Robot Programming*. Lo que piden:

- **Al menos 3 GDL**, de los cuales **2 en lazo cerrado con motores DC** (no servos ni paso a paso para esos).
- Los sensores relativos (encoder) necesitan **homing**.
- **PID obligatorio.** Registro en CSV de tiempo, consigna y posición; el informe pide **tiempo de subida,
  sobreoscilación y tiempo de establecimiento**. Métodos de ajuste vistos: Ziegler-Nichols, Cohen-Coon, CHR.
- **Seguridad:** watchdog, detección de potenciómetro desconectado (lectura 0 o 1023), PWM a 0 en `setup()`,
  límites de software.
- Buenas prácticas: filtrado EMA, encoder por interrupción, nada de `delay()` en el bucle.
- Compensación de gravedad (feedforward) en el hombro.
- **Extras valorados:** interfaz gráfica, estimación detallada u optimización del PID.
- **Tarea:** apilar cubos desde posiciones variables. El cubo es de cartulina (plantilla en papel); el lado
  real no se conoce todavía, así que el software lo deja configurable (40 mm por defecto).
- Presupuesto de referencia: 180 €. La referencia del curso usa Pololu Dual G2 + Arduino UNO.

---

## 3. Hardware

| Componente | Detalle |
|---|---|
| Microcontrolador | **Arduino UNO** |
| Motores (base, hombro, codo) | 3 × **JGB37-520B, 12 V, 45 RPM**, reductora 1:131, encoder Hall de 11 pulsos/vuelta. Par de bloqueo ≈ 10,8 kg·cm |
| Controladores | 3 × **DRV8871** (uno por motor). Sin pin EN: IN1 lleva el PWM e IN2 el sentido |
| Pinza | Servo **MG90S** |
| Sensores de ángulo | Hombro y codo: **potenciómetros lineales B10K** (≈300°) en el extremo de `Eje_Parte_1` y `Eje_Parte_2`, sujetos con un manguito y una brida |
| Base | Encoder del propio motor + **2 finales de carrera** (microinterruptores) en `BASE_TAPA_INF` |
| Alimentación | Batería **3S (11,1–12,6 V)** + interruptor general + condensador 470–1000 µF (≥ 25 V) en los 12 V |
| Mando (previsto) | Joystick (solo eje X), botón para cambiar de articulación y bumper para abrir/cerrar la pinza |
| Montaje | Todo atornillado a una **tabla de aglomerado** (unos 40 × 60 cm, 16–19 mm) |

**Decisiones de la tutoría del 10 de noviembre de 2026 (el profesor):**
- **Sin fusible:** en su lugar, un condensador para los picos de corriente. Ojo: el condensador no protege de un
  cortocircuito, así que hay que comprobar con el multímetro que no hay continuidad entre +12 V y masa antes de
  conectar la batería.
- **Sin convertidor de 5 V (buck) para el servo:** el servo toma los 5 V del Arduino, con un condensador de
  470 µF entre su rojo y su marrón. Si el Arduino se reinicia al cerrar la pinza, habría que volver a poner un
  convertidor aparte.
- **Tabla de aglomerado:** la base se atornilla a ella para que el brazo no vuelque, y en la misma tabla van el
  Arduino, los controladores y el cableado.

---

## 4. Mecánica

### Geometría (escala ×1,5)

- Hombro → codo: **L1 = 180 mm**. Codo → centro de las mordazas: **L2 = 300 mm**.
- Eje del hombro a **185 mm** de la mesa (con el suplemento de 15 mm bajo la base).
- Convenio de ángulos del firmware completo: base 0 = al frente; hombro 0 = vertical, + hacia delante;
  codo 0 = recto, + doblado hacia delante. Límites: base ±75°, hombro −60…70°, codo 15…150°.
- Alcance con cubo de 40 mm: entre ~150 y ~370 mm del eje de la base, mejor **160–300 mm** (estirado, el hombro
  de 45 RPM va justo de par).

### Cambios respecto al modelo original (todos en `IMPRIMIR/`)

- **Motores JGB37-520B** en vez de los originales: placas `Shield_1_placa` (hombro) y `Shield_2_placa` (codo)
  rediseñadas con 6 agujeros avellanados M3 para la cara del motor, separadores y semicasquillo para el potenciómetro.
- **Transmisión 3:1** en hombro y codo: piñón de 10 dientes en el motor y corona de 30 en el eje (módulo 2).
- **Base:** motor directo a `Pieza_Eje_Giro_Base`, atornillada a `BASE_TAPA_SUP` (cuerpo + pestaña de los finales
  de carrera), y `Base_suplemento_15mm` debajo para que el encoder no toque la mesa. Se atornilla a la tabla con
  4 tirafondos Ø4 por las orejetas (agujeros de 4,7 mm; 25 mm de plástico entre orejeta y suplemento).
- **Pinza:** pinza de servo (base_plate, 2 engranajes, 2 bielas, 2 mordazas) unida a la punta del antebrazo con
  `acople_punta`, `casquillo_punta` y `contraplaca_acople`, en lugar de `Brazo_Parte_3` y la muñeca. Eje de la punta:
  un M5 × 40. Las mordazas abren en horizontal.
- **Variantes de `Shield_2_placa` (placa del motor del codo):**
  - `Claude outputs/Shield_2_placa_con_cuna.stl` (63,7 × 126,7 × 44,5 mm): versión con una cuna que abraza el motor.
    **Comprobada en el ensamblaje:** mismas medidas exteriores y agujeros que `Shield_2_placa`, no choca con nada en
    todo el recorrido del codo y del hombro, sujeta mejor el motor y no tiene voladizos. Único detalle: el agujero
    del eje del motor es Ø13 mm (antes Ø15), 0,5 mm de holgura por lado; si roza, repasar con broca de 13.
  - `IMPRIMIR/2_brazo/Shield 2 - Agujeros motor.stl`: otra variante, **exportada en pulgadas** (en el slicer sale
    25,4 veces más pequeña: hay que escalarla ×25,4). Escalada mide 63,75 × 126,75 × 59,5 mm, es decir, 15 mm más
    alta que la anterior. **No se ha comprobado en el ensamblaje.**

### Pinza: apertura según el giro del servo

| Giro del servo desde cerrada | 0° | 15° | 30° | 45° | 60° | 75° | 90° |
|---|---|---|---|---|---|---|---|
| Apertura (mm) | 2,3 | 25,6 | 47,3 | 65,9 | 80,2 | 89,2 | 92,3 |

Los cubos se cogen mejor con una cara mirando a la base (la pinza cierra de lado).

### Tornillería

La lista completa, con qué une cada tornillo y el archivo de cada pieza, está en `Gripper_Rapha/TORNILLERIA.md`.
Lo más delicado:
- **M3 × 6 avellanados** para los motores de hombro y codo (12 en total): no pueden ser más largos, los agujeros del
  motor solo tienen 4 mm de rosca. El motor de la base usa 6 × M3 × 8 con arandela.
- **Prisionero M3 × 6** (llave Allen de 1,5 mm) para fijar `Pieza_Eje_Giro_Base` al eje en D del motor.
- **M5 × 30 de cabeza baja (DIN 7984)** para `Shield_2_placa` → `Brazo_Parte_1.1`: la cabeza va por dentro y no cabe
  una Allen normal.
- **M2 × 16** para los finales de carrera (alternativa: autorroscantes 2,2 × 13 o pegarlos).
- Engranajes, clips de eje y tapa superior van a presión o encajados.

---

## 5. Electrónica y cableado

> **Importante:** `Gripper_Rapha/CABLEADO/README.md` y los PNG del repositorio son de **antes** de pasar a los
> DRV8871 y de añadir el joystick. Lo correcto es lo de este apartado. Rafa tiene una versión actualizada de la
> guía de cableado (documento y página con esquemas) que puede compartir.

### Pines del Arduino UNO (versión final)

| Pin | Va a |
|---|---|
| D0, D1 | Libres (son el USB) |
| **D2** | Encoder de la base, C1 (interrupción) |
| **D3** | Final de carrera 1, NC (C a GND) |
| **D4** | Encoder de la base, C2 |
| **D5** | DRV8871 base, IN1 (PWM) |
| **D6** | DRV8871 hombro, IN1 (PWM) |
| **D7** | DRV8871 base, IN2 |
| **D8** | Botón de cambio de articulación (o SW del joystick) |
| **D9** | Servo, cable naranja (el Servo usa el Timer1: D9 y D10 ya no dan PWM) |
| **D10** | Final de carrera 2, NC (C a GND) |
| **D11** | DRV8871 codo, IN1 (PWM) |
| **D12** | DRV8871 hombro, IN2 |
| D13 | Libre |
| **A0** | Potenciómetro del hombro, pata central |
| **A1** | Potenciómetro del codo, pata central |
| **A2** | DRV8871 codo, IN2 (como salida digital) |
| **A3** | Joystick, VRx |
| A4 | Libre |
| **A5** | Bumper de la pinza, NO |
| **Vin** | +12 V de la batería, después del interruptor |
| **5V** | Fila de 5 V de la protoboard: VCC del encoder, extremos de los potenciómetros, joystick, rojo del servo |
| **GND** | Fila de masa: todo lo demás (ver abajo) |

16 pines de señal usados; quedan libres D13 y A4. Como 5V y GND reciben muchos cables, se llevan a dos filas
de una protoboard.

### Potencia (12 V)

- Batería + → interruptor → regleta de +12 V. Batería − → regleta de masa común.
- Condensador de 470–1000 µF (≥ 25 V) entre las dos regletas, cerca de los controladores. **La franja (−) a masa.**
- De la regleta de +12 V salen: el pin **Vin** del Arduino y el borne **POWER ⊕** de cada DRV8871.
- A la regleta de masa van: borne **POWER ⊖** de cada DRV8871, GND del Arduino, masa de sensores, servo,
  finales de carrera, botón, bumper y joystick. **Sin masa común las señales no funcionan.**

### Cada DRV8871

| Borne / pin | Va a |
|---|---|
| POWER ⊕ | +12 V (comprobar los símbolos impresos junto al borne antes de apretar: al revés, se rompe) |
| POWER ⊖ | Masa |
| MOTOR (los dos bornes) | Cables M1 y M2 del motor; el orden da igual (el sentido se corrige por software) |
| IN1 | Pin con PWM del Arduino (D5 / D6 / D11) |
| IN2 | Pin de sentido (D7 / D12 / A2). Si IN1 e IN2 se intercambian, el motor va mal hacia un lado |
| GND (tira de pines) | Opcional: está unido en la placa al borne ⊖ |
| VM (tira de pines) | Sin conectar (es el mismo +12 V del borne) |

El DRV8871 lleva resistencias internas que mantienen el motor parado mientras el Arduino arranca, así que no hacen
falta resistencias externas en IN1/IN2. Aguanta 6,5–45 V y unos 3,6 A de pico, y se apaga solo si se calienta.

### Cables del motor JGB37 (conector de 6 pines)

Colores habituales (comprobar con lo impreso en la placa del encoder: M1, M2, VCC, GND, C1, C2):

| Color | Pin | Base | Hombro y codo |
|---|---|---|---|
| Rojo | M1 | Borne MOTOR del DRV8871 | Borne MOTOR del DRV8871 |
| Blanco | M2 | El otro borne MOTOR | El otro borne MOTOR |
| Azul | VCC | 5 V (**nunca 12 V**) | Aislado, sin conectar |
| Negro | GND | Masa | Aislado |
| Amarillo | C1 | D2 | Aislado |
| Verde | C2 | D4 | Aislado |

Para probar un motor suelto basta con M1 a +12 V y M2 a masa (o al revés para el otro sentido). Pruebas cortas: si
el eje se bloquea, el motor se calienta.

### Resto de componentes

- **Potenciómetros B10K:** patas de los extremos a 5 V y GND (da igual cuál a cuál), la **central** a A0 (hombro)
  o A1 (codo). Condensador de 100 nF entre la central y GND, cerca del Arduino. Nunca la central a 5 V o GND.
- **Finales de carrera:** microinterruptores sin alimentación, montados en **NC**: C (común) a GND y NC al pin; NO
  libre. Con la resistencia interna (pull-up), sin pulsar el pin lee LOW y **pulsado o cable suelto lee HIGH** (así un
  cable suelto se detecta como pulsado). `brazo_prueba` v2 ya usa esta lógica (`FC_NC = true`). FC1 (D3) es el del lado al que gira la base en positivo
  (horario visto desde arriba en `brazo_prueba`). Si son módulos de 3 pines (VCC, GND, OUT), VCC a 5 V.
- **Servo MG90S:** marrón a GND, rojo a 5 V, naranja a D9. Condensador de 470 µF (≥ 10 V) entre rojo y marrón,
  la franja al marrón. Alargador de servo para los ~70–80 cm hasta la tabla.
- **Joystick:** +5V y GND a la protoboard, VRx a A3, VRy sin conectar.
- **Recorrido de cables:** un solo mazo con holgura en codo, hombro y giro de la base (~160° entre finales de
  carrera); nada cerca de coronas y piñones; marcar cada cable en los dos extremos.

---

## 6. Software

Hay **dos programas de Arduino** en `Gripper_Rapha/SOFTWARE/`:

### 6.1 `brazo_prueba/brazo_prueba.ino` — el que se usa ahora (v2, 8/12/2026)

**v2** (tras la primera prueba real, en la que el hombro caía con los motores sueltos, el servo vibraba y hubo un
corto al desconectar la pinza):
- Al encender hace solo: diagnóstico de cableado → cuenta atrás de 5 s → **autotest** (cada motor da dos
  empujones; comprueba que mueve SU sensor, detecta cables cruzados, aprende el sentido de cada sensor y dónde es
  "arriba" por la gravedad) → cuenta atrás → **secuencia** (base +15°, hombro sube 10°, codo sube 10°, abrir y cerrar
  pinza, volver) y se queda sosteniendo. Escribir cualquier cosa por el Monitor Serie la cancela.
- Motores parados = **freno** del DRV8871 (IN1 = IN2 = 1), que sujeta el brazo mucho mejor que dejarlo suelto.
- Servo: pin D9 a LOW al arrancar (no vibra), movimiento lento y se suelta (detach) al llegar.
- LED de la placa (D13) con códigos de error 1–8 (explicados al principio del archivo); el último error se guarda en
  EEPROM y se ve con `log`. Si un arranque se corta en mitad de la secuencia (caída de tensión), el siguiente no
  mueve nada y avisa (código 8).
- Detecta: potenciómetro al aire (con el pull-up interno), extremos sueltos, ruido, finales de carrera sueltos,
  encoder sin señal, sin 12 V, cables cruzados, bloqueo, no sostener la postura, no llegar a tiempo.
- Ocupa ~23 KB (71 % del UNO). Probado en un simulador con fallos inyectados (sin 12 V, potenciómetro suelto,
  finales de carrera sueltos, encoder sin señal, potenciómetros cruzados, corte de tensión).

Descripción de la versión anterior (v1), que sigue valiendo para las órdenes por terminal:

Un solo archivo para el Arduino IDE, ya preparado para los **DRV8871**. Ocupa ~19 KB (58 % del UNO). Se probó en el
simulador (homing, movimientos, límites, detección de cableado al revés).

- **Control:** PID a 100 Hz por articulación (anti-windup por integración condicional, derivada sobre la medida
  filtrada, compensación de zona muerta), trayectoria en rampa a velocidad constante.
- **Órdenes por el Monitor Serie (115200 baudios, "Nueva línea"):**
  - `base N`, `hombro N`, `codo N` → girar N grados (relativo; máximo 45° por orden).
  - `x` → parar todo; `on` / `off` → activar / soltar motores; `home` → homing de la base; `estado`; `ayuda`.
  - `prueba J` / `invertir J` → comprobar y corregir el sentido (J = base, hombro, codo).
  - `cero J` → la postura actual de hombro o codo pasa a ser 0.
  - `fc1 N` → ángulo de la base en el final de carrera 1 (por defecto +80, **hay que medirlo**).
  - `vel J N` (máx. 20 °/s), `pid` / `pid J kp ki kd`, `pinza N` (servo a N grados), `guardar`, `defecto`.
- **Convenio de signo:** **positivo = el eje del motor gira en sentido horario mirándolo desde la punta del eje.**
  Los grados son de la articulación. En hombro y codo, por el 3:1, la articulación gira en sentido contrario al motor.
- **Puesta en marcha (una vez, luego `guardar` en EEPROM):** `prueba base/hombro/codo` (mirar el primer giro; si es
  antihorario, `invertir J` y repetir) → `cero hombro`, `cero codo` → `home` → `guardar`.
- **Límites de la primera prueba:** velocidad 10 °/s base y 8 °/s hombro/codo; PWM máximo 110 / 170 / 150;
  base ±75° tras el home; hombro y codo ±70° desde su cero.
- **Seguridad:** arranca con motores sueltos; watchdog de 250 ms; paro si un potenciómetro se suelta, si un motor
  empuja a tope sin moverse 1,5 s, si una articulación gira contra el motor, si un movimiento no termina a tiempo o
  si el homing pisa el FC2; no deja mover una articulación sin su `prueba`, ni la base sin `home`.
- Ganancias de partida (sin ajustar en el brazo real): base 6/4/0,25, hombro 14/20/0,6, codo 10/16/0,4.
- **No incluye** joystick ni tareas de apilar.

### 6.2 `brazo_robotico/` — firmware completo (multi-archivo)

Abrir `brazo_robotico.ino` con el Arduino IDE (la carpeta tiene que llamarse igual). Documentado en
`SOFTWARE/README.md`. Incluye: PID con compensación de gravedad, trayectorias de jerk mínimo (articulares y en línea
recta), cinemática directa e inversa, homing, tarea `APILAR` (coger cubos y apilarlos), ensayos para el informe
(escalón, lazo abierto, autotune por relé con Ziegler-Nichols), registro CSV a 50 Hz, ajustes en EEPROM y órdenes en
mayúsculas (`HOME`, `J q0 q1 q2`, `P x y z`, `APILAR xp yp x1 y1 ...`, `SENTIDO j`, `CAL j ang`...). Convenio de
signo distinto al de `brazo_prueba` (ver 4).

> **Pendiente:** la versión de `brazo_robotico/` que hay en el repo todavía está en modo L298N
> (`MODO_DRIVER MODO_EN_IN1_IN2`) y **no funciona tal cual con los DRV8871**. Rafa tiene la versión actualizada
> (modo `MODO_IN1_IN2` para DRV8871 + módulo `joystick.cpp/.h`, ~97 % de la memoria del UNO), que aún no se ha
> subido.

### 6.3 Herramientas de PC (`SOFTWARE/pc/`, Python: pyserial, numpy, scipy, matplotlib)

- `brazo_gui.py`: interfaz gráfica (estado en vivo, mover, apilar con el ratón, botón PARO).
- `registrar_pid.py`: lanza ensayos y saca gráfica + tiempo de subida, sobreoscilación, establecimiento, error final.
- `ajuste_pid.py`: identifica el modelo de cada articulación y propone PID (SIMC, ZN por relé y optimizado por ITAE).
- `modelo.py`, `brazo_serial.py`: cinemática en Python y conexión serie.
- Estas herramientas hablan con el firmware completo (6.2), no con `brazo_prueba`.

### 6.4 Simulador (`SOFTWARE/simulacion/`)

Compila el firmware completo en el PC con un modelo de motores, sensores y gravedad (`g++`, Linux/WSL). Guiones de
ejemplo `guion_*.txt` y modo `--pty` para usar la GUI sin el brazo.

---

## 7. Estado y cosas abiertas (a 8/12/2026)

- Electrónica: decidido el cableado final (apartado 5). Falta montarlo y probar con `brazo_prueba`.
- Hay que **medir el ángulo del final de carrera 1** (`fc1 N`) y **ajustar los PID** en el brazo real.
- **Hombro con motor de 45 RPM:** sostiene bien cerca de la vertical pero va justo estirado. Si no basta, el grupo
  consideraría otro motor; mientras tanto, compensación de gravedad y trabajar entre 160 y 300 mm.
- Comprobar en la placa del DRV8871 cuál de los bornes POWER es ⊕ y cuál ⊖, y los colores reales de los cables del
  encoder.
- Subir al repo la versión de `brazo_robotico/` con DRV8871 y joystick, y actualizar `CABLEADO/`.
- La guía de montaje en PDF es anterior a la tutoría (todavía habla de fusible y convertidor de 5 V).
- Antes de apagar, dejar el brazo en reposo o sujetarlo: sin corriente, el hombro podría caer.
