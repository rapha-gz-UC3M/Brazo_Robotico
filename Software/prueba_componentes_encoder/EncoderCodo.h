#pragma once
#include <stdint.h>

// Estado de dos bits C1:C2. Cada transición válida cuenta un cuarto de ciclo.
// 00 -> 01 -> 11 -> 10 -> 00 suma 4. El signo físico depende del montaje.
struct EncoderCodo {
  uint8_t anterior = 0;
  int32_t cuentas = 0;
  uint32_t cambiosC1 = 0, cambiosC2 = 0, saltos = 0;

  void actualizar(uint8_t actual) volatile {
    static const int8_t paso[16] = {
       0,  1, -1,  0,
      -1,  0,  0,  1,
       1,  0,  0, -1,
       0, -1,  1,  0
    };
    const uint8_t previo = anterior;
    anterior = actual;
    const uint8_t cambio = previo ^ actual;
    if (cambio == 3) {
      ++saltos;  // Cambiaron los dos bits entre lecturas. El sentido es ambiguo.
      return;
    }
    if (cambio == 2) ++cambiosC1;
    if (cambio == 1) ++cambiosC2;
    cuentas += paso[(previo << 2) | actual];
  }
};
