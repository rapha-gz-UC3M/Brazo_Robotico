// PC, sin Arduino. g++ -std=c++11 tests/encoder.cpp -o prueba_encoder
#include "../EncoderCodo.h"
#include <cassert>
#include <cstdio>

int main() {
  const int ciclo[] = {0, 1, 3, 2};
  for (int i = 0; i < 4; ++i) {
    for (int d = -1; d <= 1; d += 2) {
      EncoderCodo e;
      e.anterior = ciclo[i];
      for (int j = 1; j <= 4 * 11 * 131 * 3; ++j)
        e.actualizar(ciclo[(i + 4 + j % 4 * d) % 4]);
      assert(e.cuentas == 17292 * d && e.saltos == 0);
      assert(e.cambiosC1 == 8646 && e.cambiosC2 == 8646);
      e.actualizar(e.anterior);
      e.actualizar(e.anterior ^ 3);
      assert(e.cuentas == 17292 * d && e.saltos == 1);
      assert(e.cambiosC1 == 8646 && e.cambiosC2 == 8646);
    }
  }
  EncoderCodo r;
  r.actualizar(1);
  r.actualizar(0);
  assert(r.cuentas == 0 && r.cambiosC1 == 0 && r.cambiosC2 == 2);
  puts("OK: 4 fases x 2 sentidos, ciclos, saltos, repeticion y rebote");
}
