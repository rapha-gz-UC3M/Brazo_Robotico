# Brazo_Robotico

Repositorio del brazo robótico de un grupo de Ingeniería Robótica (UC3M). Antes de hacer nada, lee el contexto
completo del proyecto: decisiones, hardware, cableado, software, estado y reglas del grupo.

@Gripper_Rapha/CONTEXTO_CLAUDE.md

## Estado al 17/12/2026

**Pruebas con motores suspendidas.** Rafa observó que el hombro baja con fuerza al conectar la batería, sin dar
ninguna orden. Mantener el brazo apoyado y la batería y el USB desconectados. La causa sigue abierta.
Antes de continuar, leer el [estado y las comprobaciones pendientes](Gripper_Rapha/CONTEXTO_CLAUDE.md#estado-actual).

Rafa está usando `prueba_componentes`. Falta confirmar qué versión quedó grabada en el UNO. La tabla del apartado 5
corresponde a los archivos actuales de `prueba_componentes`, `brazo_prueba_solo_base` y `brazo_prueba_v3_2`.
Otros programas conservan el cableado anterior. La v3.2 puede mover el hombro incluso con `PRUEBA = 1`.

Reglas rápidas:
- No modifiques nada de `Arm_Vasil/` ni de `Base_Ignacio/`: los cambios se hacen como copias dentro de `Gripper_Rapha/`.
- No hagas commit ni push salvo que te lo pidan.
- El cableado y el programa actuales son para controladores DRV8871 (ver el apartado 5 del contexto).

## Auditoría con Codex
Codex audita este proyecto (ver `AGENTS.md`). Al empezar cada sesión, lee los hallazgos abiertos de `docs/auditoria.md` y arregla o responde cada uno debajo («Respuesta de Claude: …»); no los cierres tú: los cierra Codex en la auditoría siguiente.
