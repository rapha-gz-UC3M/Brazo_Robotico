# Diagnóstico del codo · Arduino UNO R3

El motor del codo giró con el controlador del hombro. Quedan por distinguir el módulo del codo, sus conexiones
y su alimentación. El encoder informa del giro del motor. El DRV8871 sigue siendo necesario para moverlo.

![Prueba del encoder y comparación de los dos controles](../../CABLEADO/encoder_codo.png)

## Comparar módulos sin cambiar el resto del montaje

Para esta comparación se usa el [programa original](../prueba_componentes/prueba_componentes.ino).
El arranque espontáneo del hombro y la caída de brillo del LED siguen sin causa demostrada. Mientras la
alimentación sea inestable, las conexiones estén flojas o el brazo no esté sujeto, suspender las pruebas
con potencia. No conectar la LiPo directamente al motor. No confiar en `x` para abortar el pulso del original.

1. Identificar con etiquetas el módulo del hombro (H) y el del codo (C). Fotografiar las conexiones.
   Apoyar el brazo y fijar el motor del codo con el piñón separado de la corona. Los otros dos motores y
   el servo quedan desconectados. Mantener manos y cables fuera del recorrido incluso al encender.
2. Usar un solo módulo cada vez, en la posición H. Conservar D6 → IN1, D11 → IN2, los cables de potencia
   y masa común, el mismo motor y el mismo pulso breve de `motor hombro` que ya funcionó. No subir el PWM.
   Observar el eje. El mensaje de sensor del hombro no sirve para juzgar un motor desacoplado del codo.
3. Comparar H → C → H. Antes de cada cambio, apagar, desconectar batería y USB y asegurarse de que el
   circuito está sin tensión. Pasar **todos** los cables del módulo a los bornes equivalentes del otro.
   No unir sus salidas. Ante calentamiento, zumbido sin giro, caída de brillo o giro espontáneo, cortar
   la alimentación y suspender la prueba.
4. Si el mismo motor gira con H, falla con C y vuelve a girar con H, el fallo sigue al módulo C. Puede
   ser un borne, soldadura, pista o chip. Si gira con ambos, revisar el cableado original del codo y la
   alimentación en esa posición. Si falla con ambos, la comparación no identifica al culpable.
5. Para deshacer la prueba, sin tensión, restaurar la foto y los canales originales del programa.
   El hombro usa D6/D11 y el codo D3/A2. Dejar los motores desconectados hasta resolver las incidencias.

## Probar el encoder sin alimentar los motores

Usar [esta copia](prueba_componentes_encoder.ino) con `ACTUADORES = false` (predeterminado).
No conectar alimentación de potencia. Aislar los dos hilos de cada motor por separado y desconectar el servo.
Con todo apagado, verificar en el encoder las etiquetas y la compatibilidad con alimentación y señales de 5 V.
Si se desconoce el modelo o solo admite 3,3 V, detenerse. Las entradas usan las resistencias internas a 5 V.

| Conexión del codo | UNO R3 |
|---|---|
| VCC y GND del encoder | 5 V y GND, respectivamente |
| C1 y C2 | A3 y A5, respectivamente. Quitar joystick y bumper |
| Cursor del potenciómetro | A1, manteniendo el condensador existente |

El encoder de la base conserva D2/D4 y los finales conservan A4/D10. Los pines del codo se leen mediante
interrupción por cambio del puerto C. No conectar dispositivos I²C en A4/A5 durante esta prueba.

Conectar solo el USB. Seleccionar Arduino Uno y el monitor a 115200 baudios con nueva línea.

- `e` muestra una lectura. `cero codo` pone a cero las cuentas relativas, cambios por canal y saltos.
- `ver` actualiza cada 200 ms. Enviar una línea para salir. Observar si ambos contadores avanzan cuando
  gira el encoder. No forzar la reductora a mano. Si el eje no gira libremente, no insistir.
- Un solo contador activo sugiere un problema en el otro canal. `saltos` indica cambios simultáneos de ambos
  bits. Se descartan por sentido ambiguo. Cero saltos no descarta todas las pérdidas de pulsos.
- Con el piñón desacoplado, el potenciómetro puede quedarse quieto mientras el encoder cuenta.
  Los grados son relativos y estimados para la transmisión engranada. Suponiendo 11 ciclos por vuelta,
  lectura ×4, reducción 131 y engranajes 3:1, salen 17 292 cuentas por vuelta articular teórica.
  Por ejemplo, 480 cuentas equivaldrían a unos 10°. Falta verificar signo y escala físicamente.

El cero se pierde al reiniciar. Este diagnóstico no sustituye al homing, los límites físicos ni el PID.
Las órdenes manuales de motor y servo quedan reservadas para una compilación con actuadores habilitados
tras validar los controladores y el cableado normal. Para revertir, desconectar las alimentaciones, retirar
C1, C2, VCC y GND del encoder del codo, aislarlos individualmente y recuperar el programa original.

## Referencias

- [Pines del Arduino UNO R3](https://docs.arduino.cc/resources/pinouts/A000066-full-pinout.pdf)
- [DRV8871 de TI, tabla 1](https://www.ti.com/lit/ds/symlink/drv8871.pdf)
- [Medidas y transmisión del montaje](../../CONTEXTO_CLAUDE.md#estado-actual)
