# Programas anteriores al cambio de pines

[Programas de la entrega](../README.md) · [Cableado del prototipo](../../CABLEADO/README.md)

Estos seis programas documentan las primeras pruebas del brazo. **No cargarlos en el prototipo.**
Usan la asignación anterior al 17 de diciembre de 2026 y pueden iniciar movimientos al encender el UNO.

| Señal | Programas históricos | Programa de componentes de la entrega |
|---|---|---|
| Final de carrera 1 | D3 | A4 |
| IN1 del codo | D11 | D3 |
| IN2 del hombro | D12 | D11 |

## Ensayos conservados

| Programa | Objetivo |
|---|---|
| [homing_base](base_homing/homing_base/homing_base.ino) | Buscar la referencia de la base con un programa independiente |
| [brazo_prueba](brazo_prueba/brazo_prueba.ino) | Integrar el diagnóstico, el homing y la secuencia automática en la versión 3.1 |
| [prueba_1_homing](prueba_1_homing/prueba_1_homing.ino) | Ensayar la referencia de la base |
| [prueba_2_hombro](prueba_2_hombro/prueba_2_hombro.ino) | Ensayar el movimiento del hombro |
| [prueba_3_codo](prueba_3_codo/prueba_3_codo.ino) | Ensayar el movimiento del codo |
| [prueba_4_pinza](prueba_4_pinza/prueba_4_pinza.ino) | Ensayar la apertura y el cierre de la pinza |

El nombre de cada ensayo indica su objetivo. El autotest previo puede activar otras articulaciones.
