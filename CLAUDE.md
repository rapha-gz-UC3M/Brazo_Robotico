# Brazo_Robotico

Repositorio del brazo robótico de un grupo de Ingeniería Robótica (UC3M). Antes de hacer nada, lee el contexto
completo del proyecto: decisiones, hardware, cableado, software, estado y reglas del grupo.

@Gripper_Rapha/CONTEXTO_CLAUDE.md

## Cierre de la entrega · 18/12/2026

**Rafa ha dado por terminadas las pruebas físicas.** El motor del codo giró con el DRV8871 del hombro y
dejó de girar al cambiar solo el módulo por el del codo. El fallo apunta al módulo o sus conexiones.
El hombro llegó a moverse sin orden. El origen de los tirones y de la pérdida de fuerza sigue sin confirmar.
Mantener el brazo apoyado, sin batería ni USB. No reanudar las pruebas por iniciativa propia.

- [Entrega para revisión](Entrega_final/README.md) e [informe vigente](Entrega_final/Robotic_Arm_Report.pdf).
- [Pruebas, medidas y límites](Gripper_Rapha/ENSAYOS.md). El vídeo es anterior al diagnóstico final.
  Las curvas PID y el apilado son de simulación. No hay un registro físico de seguimiento articular.
- [Versiones del software](Gripper_Rapha/SOFTWARE/README.md). `prueba_componentes` se utilizó en banco.
  La copia `prueba_componentes_encoder` solo se compiló y se comprobó su contador en PC. La v3.2 puede mover
  el hombro incluso con `PRUEBA = 1`. El firmware completo conserva el modo con EN.

Reglas rápidas:
- No modifiques nada de `Arm_Vasil/` ni de `Base_Ignacio/`: los cambios se hacen como copias dentro de `Gripper_Rapha/`.
- No hagas commit ni push salvo que te lo pidan.
- Para los DRV8871, consultar el [mapa de pines](Gripper_Rapha/CABLEADO/README.md) y el apartado 5 del contexto.

## Auditoría con Codex
Codex audita este proyecto (ver `AGENTS.md`). Al empezar cada sesión, lee los hallazgos abiertos de `docs/auditoria.md` y arregla o responde cada uno debajo («Respuesta de Claude: …»); no los cierres tú: los cierra Codex en la auditoría siguiente.
