## 2026-12-18 19:37 · Auditoría de Codex

Alcance: primera revisión, 15 commits desde `2c83f14` hasta `4cb8e69` inclusive y cambios locales antes de publicar. Se excluye el repositorio independiente del gemelo digital.  
Veredicto: **OK con reservas**. Corregir primero las afirmaciones sobre seguridad y resultados. No he encontrado pérdida de archivos ni credenciales en los cambios pendientes.  
Tests: 11 compilaciones para UNO correctas, prueba del contador correcta, tres guiones de simulación ejecutados y 144 referencias locales válidas. Detalles al final.

### Hallazgos

**A-20261218-1 · Importante · [Informe](../Entrega_final/Robotic_Arm_Report.pdf), §3.2 y figura 10**  
Qué pasa: la figura dice que cualquier fallo frena todos los motores. También se presenta un cable abierto como una condición segura sin precisar el programa ni la fase.  
Prueba: en [v3.2](../Gripper_Rapha/SOFTWARE/brazo_prueba_v3_2/brazo_prueba_v3_2.ino), líneas 207–215, el frenado general depende de `pararTodo`. Las líneas 367–370 notifican un solo final activo con `false`. El autotest empieza por el hombro (444–465). Si FC1 se abre durante la búsqueda tras un autotest válido, la trayectoria puede terminar y fijar una referencia falsa (313–315, 517–545). En [componentes](../Gripper_Rapha/SOFTWARE/prueba_componentes/prueba_componentes.ino), líneas 55–64, los finales solo se muestran y el pulso bloquea la lectura de órdenes.  
Propuesta: distinguir aviso, parada de un eje y parada general en la figura. Explicar que un circuito abierto y un tope pulsado dan la misma lectura. Indicar que el homing físico quedó sin validar y que la etapa de movimiento posterior al homing depende de `PRUEBA`. Mantener las pruebas físicas cerradas.  
Estado: abierto

**A-20261218-2 · Importante · [README](../README.md), tabla de resultados e informe §§6.4 y 11, figura 11**  
Qué pasa: los 78,5 s se presentan como duración del apilado. Falta precisar el inicio del cronómetro y el intervalo de cálculo del error cuadrático medio (RMS).  
Prueba: el [guion](../Gripper_Rapha/SOFTWARE/simulacion/guion_apilar.txt) inicia HOME en 0,50 s y APILAR en 8,00 s. La reproducción local marcó las colocaciones en 26,37, 46,74 y 73,80 s. La tarea terminó en 78,36 s, **70,36 s después de la orden**. El máximo de la base fue 11,72°, coherente con 11,7° en el informe.

| Intervalo de simulación | Muestras | RMS base | RMS hombro | RMS codo |
|---|---:|---:|---:|---:|
| Orden hasta fin, 8,00–78,36 s | 3519 | 2,40° | 2,21° | 1,93° |
| Registro completo, 7,92–119,98 s | 5604 | 1,91° | 1,77° | 1,56° |
| Publicado en figura 11, intervalo sin indicar | — | 1,9° | 1,8° | 1,5° |

Propuesta: indicar «unos 78,5 s desde el inicio del guion, unos 70 s desde APILAR». Especificar la ventana y la ejecución de origen de cada RMS. La segunda ventana incluye unos 42 s de reposo y se aproxima a la publicada. No se conoce la ventana original.  
Estado: abierto

**A-20261218-3 · Importante · Informe §§5.2–5.3, tablas 7–8 y figura 9**  
Qué pasa: el texto pasa de la v3.2 al firmware completo sin identificar qué parámetros producen las curvas. El guion de ejemplo no permite repetir toda la comparación.  
Prueba: la v3.2 usa rampa de 8, tolerancia de 0,8° y máximos de 110/200/160 (líneas 73–84). [config.h](../Gripper_Rapha/SOFTWARE/brazo_robotico/config.h), líneas 32–38, 75 y 90–92, usa 25, 0,6° y 140/255/230, con compensación de gravedad inicialmente a cero. [motor.cpp](../Gripper_Rapha/SOFTWARE/brazo_robotico/motor.cpp) y [pid.cpp](../Gripper_Rapha/SOFTWARE/brazo_robotico/pid.cpp) aplican esos parámetros. La tabla 8 alcanza 255 y 230. El [guion PID](../Gripper_Rapha/SOFTWARE/simulacion/guion_pid.txt) lanza escalones de 3 s y no ejecuta las cuatro configuraciones ni los retornos de 4 s descritos. No hay CSV originales en el árbol revisado.  
Propuesta: rotular el ejemplo de v3.2, identificar los ajustes de la simulación y añadir los comandos o registros originales si existen. En su ausencia, indicar qué resultados no pueden reproducirse con los guiones entregados.  
Estado: abierto

**A-20261218-4 · Importante · Informe, tablas 1 y 14 e [inventario](../Entrega_final/Inventario_Brazo_Robótico.xlsx), Hoja 2, E14**  
Qué pasa: faltan la procedencia de los 20 € de gastos y la unidad de compra de sensores.  
Prueba: la suma de precio por cantidad de las filas 2–12 reproduce 105,25 €. La tabla 14 suma 20 € de impuestos y envío hasta 125,25 €. La hoja no documenta ese suplemento. Hay una unidad por tipo de sensor en la compra y dos finales y dos potenciómetros en el esquema.  
Propuesta: citar el justificante de los gastos o marcarlos como estimación si corresponde. Separar cantidades compradas e instaladas sin suponer el contenido de cada lote. El total aritmético es correcto.  
Estado: abierto

**A-20261218-5 · Importante · [Contexto](../Gripper_Rapha/CONTEXTO_CLAUDE.md), líneas 162, 231, 342–344 y 423**  
Qué pasa: queda ambiguo qué se verificó en D3, se considera indistinto el orden de los extremos del potenciómetro y se afirma que existe otra versión del firmware fuera del repositorio.  
Prueba: [ensayos](../Gripper_Rapha/ENSAYOS.md), líneas 18–28, documenta las lecturas en D3 y A2. Lo pendiente es la salida bajo carga. Las ecuaciones de la tabla 12 dependen del sentido de las lecturas. El firmware local usa EN y no contiene el módulo de joystick citado.  
Propuesta: separar señal medida, salida pendiente y versión externa sin verificar. Vincular el sentido de los sensores a la calibración registrada. «Estado», «Me toca a mí» y «Siguiente paso» sí reflejan el cierre.  
Estado: abierto

**A-20261218-6 · Importante · Historial, commit `67e22de`**  
Qué pasa: consta una intervención histórica de la cuenta de Rafa en la carpeta de Vasil.  
Prueba: `git show --name-status 67e22de -- Arm_Vasil` muestra una modificación de `Brazo Parte 2.2_4.par` y dos altas de exportación. Es del 21 de octubre y ya está en la referencia local de origen. No consta aquí el acuerdo de entonces ni quién ejecutó el cambio.  
Propuesta: dejar constancia del acuerdo si se conoce. No revertir ni modificar archivos de compañeros. Las carpetas de Vasil e Ignacio no tienen cambios pendientes.  
Estado: abierto

**A-20261218-7 · Menor · Guía de montaje, páginas 3 y 19, y [pinza](../Gripper_Rapha/GRIPPER/README.md), líneas 72–73**  
Qué pasa: la guía histórica conserva una nota de compras pendientes y electrónica anterior. La ficha de la pinza todavía menciona el L298N.  
Prueba: el [índice técnico](../Gripper_Rapha/README.md) ya advierte de la antigüedad de la guía. El [mapa de cableado](../Gripper_Rapha/CABLEADO/README.md) recoge el montaje con DRV8871.  
Propuesta: identificar la guía como histórica también al abrirla por separado y remitir desde la pinza al esquema vigente. En la tabla 6, atribuir los códigos LED de D13 a las pruebas automáticas.  
Estado: abierto

### Comprobaciones y alcance de la evidencia

- **Git.** `git status -uall`, `git log -15 --stat`, `git diff --no-textconv`, `git diff --cached` y `git diff --check`. Antes de esta nota había 11 modificaciones, 7 bajas y 18 altas sin seguimiento. Índice vacío. Solo avisos de finales de línea. Las seis pruebas antiguas y el STL trasladado coinciden con sus objetos en HEAD. La [copia del informe](../_descartado/2026-12-17/Robotic_Arm_Report.pdf) coincide con el original de Ignacio. Reorganización, índices e informe compartido autorizados por Rafa. Seleccionar juntos los destinos, las bajas y la copia en GitHub Desktop.
- **Historial anterior.** `78858a9` registra 125 bajas en la carpeta de Rafa con detección de renombres. Las versiones anteriores siguen recuperables desde su padre en Git. No consta un archivo equivalente en `_descartado/` para aquella reorganización de octubre. No se ha restaurado ni eliminado nada. `main` y la referencia local `origin/main` coinciden. No se consultó el remoto.
- **Privacidad.** Ambas portadas contienen los tres NIA. Confirmar el alcance de acceso antes de compartir públicamente. El PDF anterior ya está en el historial. Ningún `.env` versionado ni credenciales evidentes en el rastreo de texto. No se detectó material de prácticas en lo revisado. No se certifica el contenido interno de todos los binarios.
- **Compilación.** `arduino-cli compile --fqbn arduino:avr:uno` con la biblioteca Servo instalada, 11/11. Flash y RAM de los cinco programas actuales coinciden con la [tabla de verificación](../Gripper_Rapha/SOFTWARE/README.md). `g++ -std=c++11 -Wall -Wextra` y ejecución de [encoder.cpp](../Gripper_Rapha/SOFTWARE/prueba_componentes_encoder/tests/encoder.cpp) correctas en cuatro fases y dos sentidos. El contador sintético no prueba interrupciones físicas. Se analizaron 21 Python con `ast.parse`. No se encontraron tests Python.
- **Simulación.** `g++ -O2 -std=c++17` con los encabezados de simulación y los fuentes de `brazo_robotico`. Adaptación en memoria para Windows, omitiendo el puerto virtual POSIX y redirigiendo CSV a salida estándar y dispositivo nulo. Sin cambios en controlador, modelo ni guiones. Los guiones básico, PID y apilado terminaron. RMS calculado como raíz de la media de los cuadrados de consigna menos posición por eje. Esta simulación comprueba la secuencia de órdenes, sin modelar el agarre físico.
- **Documentación.** 17 Markdown antes de la auditoría. Referencias locales comprobadas con mayúsculas y destinos de Git incluidos los nuevos archivos. Informe de 18 páginas, 36 marcadores y 130 enlaces internos con página válida. Revisados inventario, tornillería, guía anterior y estructura de los explosionados. 31 STL de referencia y cuatro variantes en impresión. 34 piezas colocadas. Comprobación estructural de STL e imágenes, sin regenerar CAD.
- **Simulador web y vídeos.** Dos bloques JavaScript válidos. Ejecución aislada de las funciones del HTML con Node. Para 290 y 24 mm se obtienen 55,08° y 96,58°. Bandas de 148–370 y 258–314 mm. Hombro de la tabla 11 reproducido en el modelo web, 0,23 s, 14,68 % y 1,79 s. Ocho fotogramas locales por vídeo, compatibles con la separación entre movimiento físico y tarea virtual. Sin revisión del audio, reproducción exhaustiva ni prueba interactiva de Chrome.
- **Banco.** El informe, los índices y la ficha coinciden en la comparación de módulos, la incertidumbre del hombro y el deslizamiento de la pinza. El cierre se basa en lo comunicado por Rafa. Mantener el equipo sin alimentación. No se abrió el puerto serie ni se cargó firmware.

### Hallazgos anteriores

Primera auditoría. No había entradas anteriores ni archivos de sesiones, preguntas o prompts que conciliar.

Última revisión: `4cb8e69` y árbol de trabajo del 18/12/2026 · **Comprobado** en archivos y pruebas locales lo indicado arriba. **Estimados** los rangos angulares, el par y la escala del encoder. **Sin comprobar** el hardware, la repetibilidad física, las trazas originales de ajuste, la visibilidad remota y la selección final del commit.
