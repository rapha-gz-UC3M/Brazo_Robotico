# Ensayos del prototipo · 15–18 de diciembre de 2026

[Informe, apartados 8 y 9](../Entrega_final/Robotic_Arm_Report.pdf) · [Cableado](CABLEADO/README.md) · [Programas](SOFTWARE/README.md)

**Cierre de pruebas, 18/12/2026.** El motor del codo giró con el módulo del hombro. Dejó de girar al cambiar solo el módulo por el DRV8871 del codo. La comparación señala al módulo, incluidos sus bornes y soldaduras. No se aisló una avería interna del chip. No consta una segunda prueba de retorno con el módulo del hombro.

Esta ficha reúne lecturas de multímetro y del monitor serie anotadas durante las pruebas. Las lecturas son puntuales. No se registró una serie temporal de las posiciones del brazo durante el [vídeo](../Entrega_final/Video_Robotic_Arm.mp4).

## Comparación del codo

| Comprobación | Resultado observado | Alcance |
|---|---|---|
| Continuidad de D3 a IN1, A2 a IN2, GND a POWER − y regleta positiva a POWER + | 0,2 Ω en cada recorrido | Continuidad en reposo. No acredita capacidad de entregar corriente |
| Motor del codo con su cable, separado del controlador | 7,9 Ω entre los hilos rojo y blanco | Había un camino eléctrico |
| Módulo en reposo con el motor desconectado | Ambas entradas altas y 0 V entre las salidas | Compatible con el estado de freno de la [tabla 1 de TI](https://www.ti.com/lit/ds/symlink/drv8871.pdf). No comprueba las salidas durante la marcha |
| Motor del codo en el canal del hombro, D6 y D11 | Giró con el módulo del hombro y no giró con el módulo del codo | Fallo probable del módulo del codo o de sus conexiones |

### Señales del UNO para el codo

Medidas del ensayo con [prueba_componentes](SOFTWARE/prueba_componentes/prueba_componentes.ino). La tabla ya incorpora la corrección de las etiquetas D3 y A2 al transcribir las medidas. El valor de D3 es la lectura del multímetro sobre una señal PWM.

| Orden | D3 → IN1 | A2 → IN2 |
|---|---:|---:|
| Reposo | 5,07 V | 5,09 V |
| +100 durante 3000 ms | 1,97 V | −4,3 mV (aprox. 0 V) |
| −100 durante 3000 ms | 3,07 V | 5,09 V |

No se registró la tensión de salida del puente bajo carga. Los pulsos de tres segundos se usaron para observar señales. No son una pauta de movimiento para el brazo montado.

## Hombro y alimentación

Al conectar la batería, el hombro llegó a bajar con fuerza sin orden. El síntoma aparecía al tocar el cable de IN2 y persistió al mover ese mismo cable de D12 a D11. Después de recolocar varios cables cesaron los tirones. El LED de alimentación perdió brillo durante la manipulación. No se identificó un único contacto defectuoso.

| Ensayo | Observación |
|---|---|
| Antes de intercambiar los bornes del motor | Bajaba con PWM de −20 a −30. Para subir necesitaba +130 a +140 según la postura |
| Tras invertir los cables del motor | El programa detectó subida con −50 y bajada con +70. El umbral del programa es de 8 cuentas de A0 |
| Prueba posterior, cerca de la vertical | Con +100 durante 250 ms, A0 bajó entre 11 y 14 cuentas. Dos pulsos de −100 durante 300 ms dieron un cambio neto de cero y se oyó un zumbido |
| Alimentación | Lecturas anteriores de 5,083 V y 11,6 V en las dos líneas. Sin registro durante el fallo |
| GND auxiliar y POWER − del hombro | 0 Ω entre ambos puntos. Queda sin probar la calidad del retorno de potencia bajo carga |

## Sensores y transmisión

| Elemento | Medido u observado | Pendiente o estimado |
|---|---|---|
| Base | Inicio del giro con +80 horario y −20 antihorario. Tras conectar GND, el encoder contó −28 y +24 respectivamente | 2882 cuentas por vuelta según la relación nominal. Sin calibración completa del homing |
| Finales de carrera | Se intercambiaron los cables de FC1 y FC2 | Falta reconfirmar FC1 en A4 tras el cambio de pines |
| Hombro A0 | 500 atrás, 400 vertical, 200 delante | Unos 29° hacia atrás y 59° hacia delante, suponiendo 300° por 1023 cuentas |
| Codo A1 | 150 delante, 650 recto, hasta 800 atrás. Hubo saltos de señal y lecturas OL. Mejoró con 10 µF | Se eligió 250–650, unos 117°. La protección por esos límites no está implantada en las pruebas manuales |
| Encoder del codo | El [diagnóstico por USB](SOFTWARE/prueba_componentes_encoder/README.md) compiló para UNO y el contador pasó [pruebas sintéticas](SOFTWARE/prueba_componentes_encoder/tests/encoder.cpp) | Sin prueba física. La estimación de 17 292 cuentas por vuelta articular supone lectura ×4 y transmisión 3:1 |
| Pinza | El eje del servo resbala en el engranaje de Ø4,9 mm | Variantes de Ø4,6 y Ø4,4 mm sin validar |

## Qué demuestran las simulaciones

El informe recoge un apilado de tres cubos en 78,5 s en el [simulador del firmware](SOFTWARE/simulacion/). El [simulador 3D](../Entrega_final/Robotic_Arm_Simulator.html) ilustra la geometría y la secuencia de la tarea. No se verificaron el apilado físico, el ajuste final del PID ni una puesta en marcha repetible de las tres articulaciones.
