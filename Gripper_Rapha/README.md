# Integración mecánica, electrónica y control

[Entrega](../Entrega_final/README.md) · [Resultados de banco](ENSAYOS.md) · [Guía del repositorio](../README.md)

Esta carpeta reúne el diseño de la pinza, las adaptaciones de la base y del brazo, el montaje y el software.
Los diseños originales están en [Arm_Vasil](../Arm_Vasil/) y [Base_Ignacio](../Base_Ignacio/).

**Estado a 18/12/2026.** Pruebas con potencia finalizadas. El motor del codo giró al usar el controlador del
hombro. El controlador del codo sigue bajo sospecha. El arranque del hombro y el agarre de la pinza quedaron
sin resolver. El apilado se demostró en simulación.

<img src="ENSAMBLAJE/imagenes/brazo_iso.png" width="360" alt="Vista isométrica del conjunto integrado">

## Qué hay en cada carpeta

| Carpeta / archivo | Para qué |
|---|---|
| [Impresión](IMPRIMIR/README.md) | Selección de piezas, ajustes y variantes. Hay alternativas que no deben imprimirse juntas |
| [`TORNILLERIA.md`](TORNILLERIA.md) | Lista de compra de tornillos y dónde va cada uno |
| [`ENSAMBLAJE/`](ENSAMBLAJE/README.md) | El brazo entero montado (STL para Solid Edge), los motores, qué se ha cambiado respecto a las piezas originales y las comprobaciones |
| [`GRIPPER/`](GRIPPER/README.md) | Diseño de la pinza: acople a la punta del antebrazo, Solid Edge, comprobaciones y pinza original |
| [Cableado](CABLEADO/README.md) | Pines del UNO, DRV8871, sensores y diagrama del ensayo del codo |
| [Software](SOFTWARE/README.md) | Pruebas por componentes, control PID, simulador del firmware y herramientas de PC |
| [Scripts de CAD](scripts/README.md) | Generación de piezas, ensamblaje y vistas explosionadas |

La [guía de montaje anterior](Guía%20de%20montaje%20del%20brazo%20robótico.pdf) sirve de referencia mecánica.
La electrónica cambió después. Para identificar los pines, consultar la guía de cableado de esta carpeta.

## Resumen del brazo

- **Base:** motor directo a `Pieza_Eje_Giro_Base`, que va atornillada a `BASE_TAPA_SUP` para que no vuelque.
  Debajo lleva un suplemento de 15 mm para el encoder del motor. La base y el suplemento se atornillan a una
  **tabla de aglomerado** con 4 tirafondos (ver [`TORNILLERIA.md`](TORNILLERIA.md)): así el brazo no vuelca, y en
  la misma tabla van el Arduino, los controladores y el cableado.
- **Hombro y codo:** cada uno con un motor atornillado a su shield, un piñón de 10 y una corona de 30 dientes
  (3:1) y un potenciómetro en el eje.
- **Pinza:** servo MG90S a 5 V, con un condensador de 470 µF junto al conector (sin convertidor aparte).
- **Par del hombro.** El modelo estima poco margen con el brazo extendido. El fallo posterior de subida
  cerca de la vertical sigue sin diagnóstico definitivo. Véanse los [cálculos mecánicos](ENSAMBLAJE/README.md) y los [ensayos](ENSAYOS.md).
