# Contexto del proyecto: brazo robótico (UC3M)

**Actualizado el 18 de diciembre de 2026.** Recoge las decisiones del grupo, las pruebas que Rafa comunicó
en los chats con Claude y Codex y la configuración que figura en los archivos locales.

> **Cierre de pruebas decidido por Rafa.** Fallo probable del módulo del codo, arranque del hombro sin resolver
> y pinza sin validar. Mantener el brazo apoyado y las alimentaciones desconectadas.
> [Ensayos](ENSAYOS.md) · [Estado de cierre](#estado-actual) · [Entrega](../Entrega_final/README.md)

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
- **Ramas:** el 17/12/2026, `git branch --merged` en la rama local `main` ya incluye `prueba-comandos`.

### Estructura de `Gripper_Rapha/`

| Carpeta / archivo | Qué hay |
|---|---|
| `README.md` | Resumen del montaje y tabla de carpetas |
| [Ensayos](ENSAYOS.md) | Medidas del 15 al 18 de diciembre, comparación de módulos y limitaciones de las pruebas |
| `IMPRIMIR/` | **Todos los STL a imprimir**, en 3 subcarpetas: `1_base`, `2_brazo`, `3_gripper`, con su `README.md` (relleno, soportes, orden) |
| `ENSAMBLAJE/` | Ensamblaje completo: `piezas_colocadas/` (cada pieza en su sitio), `transformaciones.json`, motores de referencia, imágenes y `explosionados/` (7 vistas explosionadas en PNG y en `Explosionados_brazo_robotico.pdf`) |
| `GRIPPER/` | Diseño de la pinza y notas (peso, servo, apertura) |
| `TORNILLERIA.md` | Lista completa de tornillos, tuercas y arandelas, y para qué es cada uno |
| `CABLEADO/` | Pines del DRV8871, diagrama del ensayo del codo y guía histórica para controladores con EN |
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
  - [Shield_2_placa_con_cuna.stl](IMPRIMIR/2_brazo/variantes/Shield_2_placa_con_cuna.stl) (63,7 × 126,7 × 44,5 mm). Variante con una cuna que abraza el motor.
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

> **Importante.** La [guía de cableado](CABLEADO/README.md) distingue el montaje DRV8871 de los PNG históricos
> `esquema_alimentacion.png` y `esquema_senales.png`. La tabla describe la asignación nominal en los programas
> del apartado 6.1. El diagnóstico adicional del encoder reutiliza A3 y A5. No consta cómo quedó conectado
> el prototipo después de intercambiar los módulos.

### Pines del Arduino UNO en los programas de prueba del 17/12/2026

| Pin | Va a |
|---|---|
| D0, D1 | Libres (son el USB) |
| **D2** | Encoder de la base, C1 (interrupción) |
| **D3** | DRV8871 codo, IN1 (PWM). Antes en D11. Pendiente verificar la respuesta con D3 |
| **D4** | Encoder de la base, C2 |
| **D5** | DRV8871 base, IN1 (PWM) |
| **D6** | DRV8871 hombro, IN1 (PWM) |
| **D7** | DRV8871 base, IN2 |
| **D8** | Reservado para el botón de cambio de articulación (o SW del joystick). Sin usar en las tres pruebas |
| **D9** | Servo, cable naranja (el Servo usa el Timer1: D9 y D10 ya no dan PWM) |
| **D10** | Final de carrera 2, NC (C a GND) |
| **D11** | DRV8871 hombro, IN2. Antes en D12. El movimiento involuntario persiste con el mismo cable |
| D12 | Sin uso en esta configuración. No se ha demostrado una avería del pin |
| D13 | LED de diagnóstico en `brazo_prueba_solo_base` y `brazo_prueba_v3_2` |
| **A0** | Potenciómetro del hombro, pata central |
| **A1** | Potenciómetro del codo, pata central |
| **A2** | DRV8871 codo, IN2 (como salida digital) |
| **A3** | Joystick, VRx |
| **A4** | Final de carrera 1, NC (C a GND). Antes en D3 |
| **A5** | Bumper de la pinza, NO |
| **Vin** | +12 V de la batería, después del interruptor |
| **5V** | Fila de 5 V de la protoboard: VCC del encoder, extremos de los potenciómetros, joystick, rojo del servo |
| **GND** | Fila de masa: todo lo demás (ver abajo) |

El joystick y el bumper son parte del diseño previsto. Los programas de prueba no los leen. El traslado de IN2
del hombro a D8 fue una propuesta sin aplicar y entraría en conflicto con el botón previsto. Los 5 V y GND
se distribuyen en dos filas de la protoboard.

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
| MOTOR (los dos bornes) | Cables M1 y M2. El orden determina el sentido. En el hombro se invirtieron el 17/12 (apartado 7) |
| IN1 | Pin con PWM del Arduino (D5 base / D6 hombro / D3 codo) |
| IN2 | Pin de sentido (D7 base / D11 hombro / A2 codo). Si IN1 e IN2 se intercambian, el motor va mal hacia un lado |
| GND (tira de pines) | Opcional: está unido en la placa al borne ⊖ |
| VM (tira de pines) | Sin conectar (es el mismo +12 V del borne) |

El [DRV8871 de Texas Instruments](https://www.ti.com/lit/ds/symlink/drv8871.pdf) admite 6,5–45 V y hasta 3,6 A
de pico. Las entradas tienen resistencias internas a masa (apartado 6.5). Según la tabla 1 del apartado 7.3.1,
con ambas entradas a nivel bajo el motor queda libre. Con ambas a nivel alto hay frenado eléctrico, que no garantiza
que el brazo mantenga su postura. Si una sola entrada pasa a nivel bajo mientras la otra sigue alta, el puente
acciona el motor. Ver el [incidente del hombro](#estado-actual).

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

En hombro y codo se conserva el conector del motor. En el extremo libre del mazo, aislar VCC, GND, C1 y C2
por separado, sin cortar los hilos. Recogerlos lejos de los engranajes. El encoder de la base sí necesita masa.

### Resto de componentes

- **Potenciómetros B10K:** patas de los extremos a 5 V y GND (da igual cuál a cuál), la **central** a A0 (hombro)
  o A1 (codo). El diseño inicial preveía 100 nF entre la central y GND. Rafa montó **10 µF en A1** por los saltos
  del codo. No consta qué condensador lleva A0. Nunca conectar la central directamente a 5 V o GND.
- **Finales de carrera:** microinterruptores sin alimentación, montados en **NC**: C (común) a GND y NC al pin; NO
  libre. Con la resistencia interna (pull-up), sin pulsar el pin lee LOW y **pulsado o cable suelto lee HIGH** (así un
  cable suelto se detecta como pulsado). `prueba_componentes` muestra ambos estados sin impedir el movimiento.
  FC1 (A4, antes D3) es el del lado al que gira la base en positivo
  (horario visto desde arriba en `brazo_prueba`). Si son módulos de 3 pines (VCC, GND, OUT), VCC a 5 V.
- **Servo MG90S:** marrón a GND, rojo a 5 V, naranja a D9. Condensador de 470 µF (≥ 10 V) entre rojo y marrón,
  la franja al marrón. Alargador de servo para los ~70–80 cm hasta la tabla.
- **Joystick:** +5V y GND a la protoboard, VRx a A3, VRy sin conectar.
- **Recorrido de cables:** un solo mazo con holgura en codo, hombro y giro de la base (~160° entre finales de
  carrera); nada cerca de coronas y piñones; marcar cada cable en los dos extremos.

---

## 6. Software

### 6.1 Programas de prueba y compatibilidad

Estos tres archivos de `SOFTWARE/` coinciden con el apartado 5 en las constantes de motores, sensores y finales
de carrera. Es una comprobación del código local. No acredita qué binario está en el Arduino.

| Programa | Comportamiento previsto al encender |
|---|---|
| [prueba_componentes](SOFTWARE/prueba_componentes/prueba_componentes.ino) | El que Rafa indica que usa. En `setup()` ordena frenar los tres motores y espera órdenes por serie. Sin PID ni homing |
| [brazo_prueba_solo_base](SOFTWARE/brazo_prueba_solo_base/brazo_prueba_solo_base.ino) | Prueba automática de la base, homing y recorrido entre finales. Ordena frenar hombro y codo sin PID |
| [brazo_prueba_v3_2](SOFTWARE/brazo_prueba_v3_2/brazo_prueba_v3_2.ino) | Arranque automático activado. `PRUEBA = 1` selecciona homing, pero `autotest()` intenta mover primero el hombro, después el codo y luego la base |

El [diagnóstico adicional del encoder del codo](SOFTWARE/prueba_componentes_encoder/README.md) conserva A1
y usa C1 en A3 y C2 en A5, sin joystick ni bumper. Cuenta ambos flancos de ambos canales. La conversión
de 17 292 cuentas por vuelta articular es una estimación. No se usó para el intercambio de módulos.

**Monitor serie de `prueba_componentes`** a 115200 baudios, con nueva línea.

- `e` muestra encoder, A0, A1 y finales de carrera. `ver` repite las lecturas cada 200 ms hasta recibir datos.
- `motor J N [ms]` aplica un PWM entre −150 y +150 durante 250 ms por defecto. El argumento opcional admite
  50–3000 ms. Se añadió para observar la salida del controlador con el motor desconectado.
- **`x` no interrumpe un pulso en curso.** En `probarMotor()`, `delay(ms)` bloquea la lectura de órdenes hasta
  que acaba el pulso. Tampoco se vigilan los topes durante ese tiempo. El programa frena y después compara
  sensores. Exige un cambio de 10 cuentas del encoder o de 8 del potenciómetro correspondiente para mostrar
  `OK`. Un movimiento pequeño puede quedar por debajo del umbral.
- `servo N` pide un ángulo de 0 a 180° y desconecta la señal al cabo de unos 1,5 s. Falta calibrar la pinza.

**Cableado antiguo.** El [histórico](SOFTWARE/historico/README.md) contiene `brazo_prueba` v3.1,
`homing_base` y las cuatro pruebas individuales. Conservan FC1 en D3, IN1 del codo en D11 e IN2
del hombro en D12. No usarlos con el cableado del apartado 5.

**Grado de verificación.** El 18/12 se compilaron los tres programas de la tabla, la copia para el encoder
y `brazo_robotico` para `arduino:avr:uno`, con Arduino CLI 1.6.0, AVR 1.8.8 y Servo 1.3.0.
Se documentan los [resultados y comandos](SOFTWARE/README.md#verificación-sin-placa).
El [ensayo del contador](SOFTWARE/prueba_componentes_encoder/tests/encoder.cpp) pasó
en PC con señales sintéticas. La copia de diagnóstico no se cargó en el UNO. La v3.3 quedó como propuesta.

#### Historial de las versiones v1 y v2 (8/12/2026)

Las notas siguientes describen versiones anteriores. Sus órdenes, pines, límites y resultados de simulación
no se deben extrapolar a los programas actuales.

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

Descripción de la versión anterior (v1) y sus órdenes por terminal.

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

> **Pendiente.** El [config.h local](SOFTWARE/brazo_robotico/config.h) sigue en modo L298N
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

<a id="estado-actual"></a>

## 7. Estado al 18/12/2026

### Cierre de pruebas y documentación

Rafa decidió terminar las pruebas físicas. El [informe vigente](../Entrega_final/Robotic_Arm_Report.pdf)
separa la demostración grabada de la última comparación de controladores. El PDF del 17/12 se conserva
en `_descartado/2026-12-17/`. La [ficha de ensayos](ENSAYOS.md) recoge las lecturas con sus limitaciones.

**Codo.** Con el mismo motor y el canal del hombro, el módulo del hombro permitió el giro y el módulo
del codo no. No consta una tercera prueba de retorno. Las lecturas de D3 y A2, una vez aclarado el orden
de las etiquetas, concuerdan con lo esperado. El resultado señala al conjunto del DRV8871 del codo.
No se aisló un fallo del chip ni se verificó la operación bajo carga. No se sustituyó el controlador por un encoder.

### Incidente abierto del hombro

**Observado por Rafa.** Al conectar la batería, el hombro baja de inmediato y con fuerza, sin orden del monitor
serie. Antes se movía al tocar el cable de IN2 en D12. Rafa trasladó ese mismo Dupont a D11 y el síntoma
persistió. Usa `prueba_componentes`. No cambió el cable ni instaló las resistencias externas de 10 kΩ propuestas
en el chat. No consta si volvió a cargar el programa tras cambiar de pin.

**Comprobado en el código.** En [prueba_componentes.ino](SOFTWARE/prueba_componentes/prueba_componentes.ino),
`setup()` pone D6 e IN2 (D11) a nivel alto. Con el sentido del motor que Rafa midió tras intercambiar los bornes,
si IN1 sigue alta e IN2 cae a nivel bajo, el [DRV8871, tabla 1](https://www.ti.com/lit/ds/symlink/drv8871.pdf)
manda bajar de forma continua. No se midieron esas dos señales durante el incidente.

**Hipótesis pendientes.** Puede haber un falso contacto en el Dupont, conector, protoboard o soldadura de IN2.
También se debe descartar que el programa grabado siga usando D12 para el hombro y D11 para el codo.
No se ha demostrado una avería de D11, D12 o del controlador. Las resistencias propuestas no se han probado
ni se consideran una protección validada.

**Actualización del 18/12.** Los tirones cesaron tras recolocar varios cables. El LED de alimentación perdió
brillo al moverlos. Se midieron 0 Ω entre el GND auxiliar y POWER −. Falta establecer la calidad del retorno
de potencia bajo carga. En una prueba posterior el hombro bajaba con +100 y zumbaba sin subir con −100.
No se considera cerrado el fallo.

### Me toca a mí (Rafa)

Revisar el informe, los cambios y los archivos nuevos en GitHub Desktop. El prototipo queda apoyado y sin
alimentación. No se necesitan pruebas físicas adicionales para esta revisión documental.

### Siguiente paso

La entrega se revisa desde el [índice principal](../README.md). Los puntos técnicos que siguen abiertos
se conservan como limitaciones y posibles líneas futuras. No iniciar nuevos ensayos ni hacer commit o push.

### Medidas y pruebas del 15 al 17/12/2026

Las lecturas proceden de las pruebas que Rafa describió en los chats. Son valores puntuales del montaje en
ese momento. Los grados inferidos de los potenciómetros y los diagnósticos de causa se indican por separado.

- **Alimentación.** Rafa midió 5,083 V entre 5 V y GND y 11,6 V entre la regleta de potencia y masa.
  No constan tensiones por celda, carga restante, tensión bajo carga ni una comprobación de transitorios en el USB.
  Se propusieron cuatro o cinco condensadores de 100 µF en paralelo en potencia. Falta confirmar qué se montó.
- **Finales de carrera.** Los dos respondían con el cableado anterior. Rafa intercambió los cables porque FC2
  se activaba al girar en sentido horario visto desde arriba. Tras mover FC1 de D3 a A4 en el código, falta
  comprobar de nuevo que FC1 corresponde al giro horario y FC2 (D10) al antihorario.
- **Base.** Hubo un arranque horario rápido sin orden. Más tarde, en reposo, Rafa midió 5,068 V en ambas
  entradas y 0 V entre bornes de motor. Después pudo mover la base por órdenes. La causa del arranque sigue
  sin aclararse. Las mediciones en reposo no permiten descartarlo.
- **Codo.** No respondió con IN1 en D11. En reposo se midieron 5,068 V en IN1, 5,1 V en IN2 y 0 V entre bornes.
  Las [pruebas posteriores](ENSAYOS.md) verificaron la señal en D3 y compararon los módulos.

### Recorrido de las articulaciones

| Sensor | Delante | Referencia | Atrás |
|---|---|---|---|
| Hombro A0 | 200, tope | 400, brazo vertical | 500, tope |
| Codo A1 | 150, tope. Rafa elige 250 como límite | 650, antebrazo alineado | Se observó hasta 800. Rafa elige 650 como límite |

- **Estimación.** Si el potenciómetro gira igual que el eje y cubre 300° en 1023 cuentas, el hombro recorre
  unos 29° hacia atrás y 59° hacia delante desde la vertical. El codo recorre unos 117° entre 250 y 650.
  En ambos sensores la lectura disminuye al ir hacia delante.
- **Riesgo en A1.** Al girar rápido se observaron saltos de 0 a 1023 y lecturas ocasionales de `OL` en el
  multímetro. Rafa prefirió mantener el potenciómetro pegado. El condensador de 10 µF entre A1 y GND mejoró
  la lectura, pero queda por verificar el contacto. Las primeras estimaciones de 450 y 750 quedan descartadas.
- **Límites pendientes.** La v3.2 usa ±60° desde la postura inicial para hombro y codo. Desde la vertical,
  60° hacia atrás excederían los 29° estimados del hombro. El firmware completo prevé −60° a +70° para el hombro.
  `prueba_componentes` no aplica límites de posición. Los topes medidos y el intervalo elegido para el codo
  aún no están implementados como protecciones en estos programas.

### Motores y encoder

| Prueba con `prueba_componentes` | PWM observado | Resultado |
|---|---|---|
| Base, 16/12 | +80 / −20 | Inicio de giro horario / antihorario visto desde arriba |
| Hombro antes de invertir los bornes, 17/12 | −20 a −30 / +130 a +140 | Bajaba / subía, según postura. A0 rondaba 315–345 y cambiaba de 3 a 11 cuentas por pulso |
| Hombro tras intercambiar rojo y blanco, 17/12 | −50 / +70 | El programa detectó subida / bajada. El umbral de detección es de 8 cuentas de A0 |
| Codo | Sin medir | Sentido y umbrales pendientes |

- Al encoder de la base le faltaba GND. Tras conectarlo, se registraron −28 cuentas con +80 y +24 con −20.
  El signo es opuesto al PWM. La v3.2 aprende el sentido en el autotest y el firmware completo ofrece `INVENC`.
  La estimación de 2882 cuentas por vuelta (22 × 131) sigue pendiente de contrastar con un giro conocido dentro
  de los límites. Con esa escala, −28 cuentas equivalen a unos −3,5°.
- Con PWM en IN1, el programa alterna marcha y rueda libre en positivo, marcha y freno en negativo.
  Esto puede contribuir a la diferencia entre sentidos. Los valores medidos dependen de la postura y de la carga.
  No demuestran que sobre par para sostener el brazo estirado ni que el PID esté ajustado.
- El intercambio de bornes del hombro cambió el sentido. Para restaurar la configuración anterior habría que
  volver a intercambiar rojo y blanco del motor sin alimentación, documentar el cambio y revisar los signos
  antes de cualquier prueba. Mantener la configuración actual durante el diagnóstico.

### Pinza

El estriado del servo resbala dentro del agujero liso de Ø4,9 mm de `gear_right`. Se conservan el original
y dos variantes del 16/12 para probar el ajuste a presión, primero [Ø4,6 mm](IMPRIMIR/3_gripper/gear_right_eje4_6.stl)
y después [Ø4,4 mm](IMPRIMIR/3_gripper/gear_right_eje4_4.stl) si la primera queda suelta. No consta que se
hayan impreso ni probado. [build_gripper.py](scripts/build_gripper.py) conserva `SPLINE = 4.9`.
Quedan pendientes la fijación y la calibración de apertura y cierre. Los valores de 100° y 60° de la v3.2
son provisionales.

### Posibles mejoras fuera del alcance de la entrega

- Verificar polaridades, identificación de cables, alimentación y las dos entradas de cada controlador. Aclarar
  también el arranque espontáneo de la base. Medir el ángulo real de FC1 antes de dar por válido el homing.
- Mantener la v3.2 como referencia. Si se retoma la propuesta v3.3, trabajar en una copia. Evaluar límites
  fijos con margen, detección de pérdida de señal y PWM mínimo por sentido. Validar que el filtrado no oculte
  un sensor desconectado. Ajustar los PID en el brazo real y comprobar el margen de par del hombro.
- Integrar el firmware completo para DRV8871 y joystick. Actualizar los dos esquemas antiguos y la guía de
  montaje en PDF, anterior a la tutoría del 10/11.
