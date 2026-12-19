// =====================================================================================================
//  brazo_prueba_solo_base.ino  -  Prueba de la BASE del brazo robótico (UC3M). Basado en brazo_prueba v3.2.
//
//  SOLO SE MUEVE LA BASE. El hombro y el codo quedan FRENADOS (IN1 = IN2 = 1) todo el tiempo, sin PID, y la
//  pinza no se mueve. El freno solo sujeta con 12 V en los DRV8871: SUJETA EL BRAZO o apóyalo antes de
//  encender, porque el hombro puede bajar poco a poco por su peso.
//
//  AL ENCENDER (con o sin portátil):
//    1. Diagnóstico de cableado (sin mover nada): finales de carrera y arranque anterior. Los potenciómetros
//       solo se miran para avisar: si están bien conectados, sirven para detectar que el motor de la base
//       mueve el hombro o el codo (cables cruzados); si no lo están, no se para nada.
//    2. Cuenta atrás de ESPERA_S (LED rápido). Escribir cualquier cosa por el Monitor Serie la CANCELA.
//    3. Autotest de la base: dos empujones cortos (+ y -). Comprueba que el encoder se mueve con el motor de
//       la base, aprende su sentido y empieza a sostener la base con el PID.
//    4. Cuenta atrás de ESPERA2_S, HOMING de la base (gira en + a VEL_HOMING grados/s, con PID, hasta FC1),
//       y RECORRIDO de un final de carrera al otro a VEL_RECORRIDO grados/s: FC1 -> FC2 -> FC1 (VIAJES veces).
//       Imprime los grados entre FC1 y FC2. Al acabar vuelve al centro (0) y la base queda sostenida (LED lento).
//    Si algo falla: el LED de la placa (pin 13) parpadea N veces, pausa, y repite (código de error abajo).
//    El último error se guarda: al conectar el portátil, escribe "log" para verlo.
//
//  CÓDIGOS DEL LED:
//    4 = base: el motor no se mueve o el encoder no da señal (C1 a D2, C2 a D4, VCC a 5 V, 12 V al DRV8871)
//    5 = final de carrera pulsado o desconectado (son NC: C a GND, NC a A4 / D10)
//    6 = cables cruzados: el motor de la base mueve el sensor del hombro o del codo
//    7 = la base no sostiene, se bloquea, oscila o no llega
//    8 = el arranque anterior se cortó en mitad de la secuencia (caída de tensión)
//
//  ÓRDENES (Monitor Serie, 115200 baudios, "Nueva línea"). + = eje del motor en sentido horario:
//    base N   girar N grados        x   parar (frenar) todo
//    secuencia | test | estado | log | home | minimo | pwm base N | invertir base | vel base N | pid base kp ki kd
//    guardar | ayuda
//    (hombro, codo y pinza no se mueven en este programa)
//
//  Conexiones (DRV8871):
//    Base:   IN1 D5,  IN2 D7      Encoder C1 D2, C2 D4      Finales de carrera (NC): FC1 A4, FC2 D10
//    Hombro: IN1 D6,  IN2 D11     Potenciómetro A0          (frenado)
//    Codo:   IN1 D3,  IN2 A2      Potenciómetro A1          (frenado)     Servo D9 sin señal     LED: D13
// =====================================================================================================
#include <EEPROM.h>
#include <avr/wdt.h>

// ---------------------------------------------- PINES ------------------------------------------------
const uint8_t PIN_ENC_A = 2, PIN_ENC_B = 4, PIN_FC1 = A4, PIN_FC2 = 10, PIN_SERVO = 9, PIN_LED = 13;
const uint8_t PIN_POT[2] = { A0, A1 };              // hombro, codo
const uint8_t PIN_IN1[3] = { 5, 6, 3 };             // base, hombro, codo (con PWM)
const uint8_t PIN_IN2[3] = { 7, 11, A2 };           // sentido
const bool    FC_NC = true;                         // finales de carrera conectados en NC (C a GND, NC al pin)

// ---------------------------------------------- SECUENCIA AUTOMÁTICA ---------------------------------
const bool    SECUENCIA_AUTO   = true;              // false: al encender solo hace el diagnóstico
const bool    HOMING_AUTO      = true;              // homing de la base (contra FC1) antes de la secuencia
const float   HOMING_MAX_GIRO  = 150;               // grados que puede girar buscando FC1 antes de dar error
const float   VEL_HOMING       = 0.5;               // grados/s buscando FC1 (muy lento: toca FC1 con suavidad)
const float   VEL_RECORRIDO    = 0.5;               // grados/s de FC1 a FC2, de vuelta y al centro (muy lento)
const float   RECORRIDO_MAX_GIRO = 200;             // grados que puede girar de un final de carrera al otro antes de dar error
const uint8_t VIAJES           = 1;                 // idas y vueltas FC1 -> FC2 -> FC1
const uint8_t ESPERA_S         = 2;                 // segundos de cuenta atrás antes del autotest
const uint8_t ESPERA2_S        = 1;                 // segundos de cuenta atrás entre autotest y secuencia
const bool    VOLVER_AL_CENTRO = true;              // al acabar, llevar la base a 0 (centro) desde FC1
const int8_t  SUBIR_DEF[3]     = { 1, 1, 1 };       // si no se puede saber dónde es "arriba", este signo

// ---------------------------------------------- LÍMITES ----------------------------------------------
const int16_t PWM_MAX[3]   = { 45, 200, 160 };      // de 255. Base: tope bajo = cada tirón es lento (ajústalo con "minimo" y "pwm base N")
const int16_t PWM_MIN[3]   = { 35, 40, 40 };        // PWM que vence el rozamiento (zona muerta)
const int16_t PWM_RAMPA    = 8;                     // cambio máximo de PWM por ciclo (arranques suaves)
const int16_t PWM_TEST[3]  = { 90, 160, 130 };      // PWM MÁXIMO de los empujones del autotest (en la base, como mucho pwmMax)
int16_t pwmMax[3] = { PWM_MAX[0], PWM_MAX[1], PWM_MAX[2] };   // valores en uso: se cambian por serie con "minimo" y "pwm base N"
int16_t pwmMin[3] = { PWM_MIN[0], PWM_MIN[1], PWM_MIN[2] };   // (no se guardan: para dejarlos fijos, cámbialos en PWM_MAX y PWM_MIN)
const uint16_t T_TEST_MS   = 700;                   // duración máxima de cada empujón
const float   PULSO_GRADOS = 4;                     // el empujón se corta en cuanto la articulación se mueve esto
const float   VEL_DEF[3]   = { 1, 6, 6 };           // grados/s (base lenta también en las órdenes "base N")
const float   VEL_TOPE     = 20;
const float   PASO_MAX     = 45;                    // grados como máximo en una orden
const float   LIM_BASE     = 75;                    // ± grados de la base, después del home
const float   LIM_REL      = 60;                    // ± grados desde la postura de arranque (si no hay home)
const float   TOL          = 0.8;                   // grados: dentro de esto el PID solo sostiene
const float   TOL_LLEGADA  = 1.5;                   // grados: movimiento terminado

// ---------------------------------------------- SENSORES ---------------------------------------------
const float ENC_CUENTAS_VUELTA = 22.0 * 131.0;      // 11 pulsos x 2 flancos x reductora 1:131
const float POT_GRADOS_CUENTA  = 300.0 / 1023.0;
const int   POT_MIN_OK = 8, POT_MAX_OK = 1015;

const char *NOMBRE[3] = { "base", "hombro", "codo" };
const float DT = 0.01;                              // 100 Hz

// ---------------------------------------------- AJUSTES (EEPROM) ---------------------------------------
// Mismo formato que brazo_prueba: comparten los ajustes guardados (sentido, PID, velocidades).
struct Ajustes {
  uint16_t magia;
  int8_t inv[3];                                    // 1 = invertir el motor para que + sea horario
  float kp[3], ki[3], kd[3], vel[3];
  float ang_fc1;
};
struct Registro {                                   // lo que pasó en el último arranque
  uint16_t magia;
  uint8_t enMarcha;                                 // 1 mientras corre la secuencia (si se queda a 1: se cortó)
  uint8_t ultimoCodigo, ultimoPaso;
  uint16_t arranques;
  uint16_t programa, detalle;                       // qué programa lo grabó y qué texto de error
  float qErr[3];                                    // ángulos de base, hombro y codo al fallar
};
const uint16_t MAGIA = 0xB5A3, MAGIA_REG = 0x51C8;
// huella de esta compilación: el texto del error guardado solo se puede leer con el mismo programa
const uint16_t PROGRAMA = (__TIME__[3] - '0') * 600 + (__TIME__[4] - '0') * 60 + (__TIME__[6] - '0') * 10 + (__TIME__[7] - '0') + (__TIME__[1] - '0') * 3600;
const int DIR_REG = 100;
Ajustes aj; Registro reg;

void ajustesPorDefecto() {
  aj.magia = MAGIA;
  const float kp[3] = { 6, 14, 10 }, ki[3] = { 4, 20, 16 }, kd[3] = { 0.25, 0.6, 0.4 };
  for (uint8_t j = 0; j < 3; j++) { aj.inv[j] = 0; aj.kp[j] = kp[j]; aj.ki[j] = ki[j]; aj.kd[j] = kd[j]; aj.vel[j] = VEL_DEF[j]; }
  aj.ang_fc1 = 80;
}
void guardarReg() { EEPROM.put(DIR_REG, reg); }

// ---------------------------------------------- ESTADO ------------------------------------------------
enum Modo : uint8_t { REPOSO, ACTIVO, HOMING, FALLO };
Modo modo = REPOSO;
volatile long enc = 0;
float potf[2] = { 512, 512 };
int potCrudo[2] = { 512, 512 };
bool potOk[2] = { false, false };                   // potenciómetro bien conectado (solo para detectar cables cruzados)
int8_t sgn[3] = { 1, 1, 1 }, subir[3] = { 1, 1, 1 };
bool sano[3] = { false, false, false };             // sensor comprobado y sentido aprendido en el autotest
bool sostener[3] = { false, false, false };
float q[3], ref[3], objetivo[3], qAnt[3], qInicio[3], integ[3], dFilt[3];
float offBase = 0, cero[2] = { 0, 0 };
int16_t uAplic[3];
bool moviendo[3], homed = false;
bool buscandoFinal = false;                         // true mientras la base va hacia un final de carrera (sin límites blandos)
uint16_t dentro[3];
uint32_t tLimite[3];
uint32_t tSat[3], tVent[3], tLejos[3]; float qSat[3], qVent[3]; uint8_t reves[3];
uint8_t codigoError = 0;

// ---------------------------------------------- SENSORES ---------------------------------------------
void isrEncoder() {
  bool a = PIND & (1 << 2), b = PIND & (1 << 4);    // D2 y D4
  enc += (a == b) ? 1 : -1;
}
long leerEnc() { noInterrupts(); long e = enc; interrupts(); return e; }
float crudo(uint8_t j) {
  if (j == 0) return leerEnc() * 360.0 / ENC_CUENTAS_VUELTA;
  return (potf[j - 1] - 512) * POT_GRADOS_CUENTA;
}
void leerSensores() {
  for (uint8_t k = 0; k < 2; k++) {
    analogRead(PIN_POT[k]);
    potCrudo[k] = analogRead(PIN_POT[k]);
    potf[k] += 0.35 * (potCrudo[k] - potf[k]);
  }
  q[0] = sgn[0] * crudo(0) - offBase;
  for (uint8_t j = 1; j < 3; j++) q[j] = sgn[j] * crudo(j) - cero[j - 1];
}
// sensor que se puede usar para ver si se mueve otra articulación: el encoder siempre, un potenciómetro
// solo si el diagnóstico lo vio bien conectado (uno al aire da lecturas que saltan solas)
bool sensorUtil(uint8_t k) { return k == 0 || potOk[k - 1]; }
bool fcPulsado(uint8_t pin) { bool alto = digitalRead(pin) == HIGH; return FC_NC ? alto : !alto; }
bool fc1() { return fcPulsado(PIN_FC1); }
bool fc2() { return fcPulsado(PIN_FC2); }

// ---------------------------------------------- MOTORES (DRV8871) -------------------------------------
// pwm > 0: el eje gira en sentido horario (con "inv" bien puesto). pwm = 0: FRENO (IN1 = IN2 = 1), que
// sujeta mucho mejor que dejar el motor suelto y evita que el hombro caiga por su peso.
void escribirMotor(uint8_t j, int pwm) {
  if (aj.inv[j]) pwm = -pwm;
  pwm = constrain(pwm, -255, 255);
  if (pwm == 0)     { digitalWrite(PIN_IN2[j], HIGH); analogWrite(PIN_IN1[j], 255); }
  else if (pwm > 0) { digitalWrite(PIN_IN2[j], LOW);  analogWrite(PIN_IN1[j], pwm); }
  else              { digitalWrite(PIN_IN2[j], HIGH); analogWrite(PIN_IN1[j], 255 + pwm); }
}
void motor(uint8_t j, int pwm) {
  if (j != 0) pwm = 0;                              // SOLO BASE: hombro y codo siempre frenados
  pwm = constrain(pwm, -pwmMax[j], pwmMax[j]);
  if (pwm > uAplic[j] + PWM_RAMPA) pwm = uAplic[j] + PWM_RAMPA;
  if (pwm < uAplic[j] - PWM_RAMPA) pwm = uAplic[j] - PWM_RAMPA;
  uAplic[j] = pwm;
  escribirMotor(j, pwm);
}
void frenar(uint8_t j) { uAplic[j] = 0; moviendo[j] = false; sostener[j] = false; escribirMotor(j, 0); }
void frenarTodo() { for (uint8_t j = 0; j < 3; j++) frenar(j); }

// ---------------------------------------------- LED Y ERRORES ----------------------------------------
// patrón: 0 = apagado, 1 = cuenta atrás (rápido), 2 = en marcha (fijo), 3 = terminado (lento), 10+N = error N
uint8_t patronLed = 0;
void actualizarLed() {
  uint32_t t = millis();
  bool on = false;
  if (patronLed == 1) on = (t / 100) % 2;
  else if (patronLed == 2) on = true;
  else if (patronLed == 3) on = (t / 1000) % 2;
  else if (patronLed > 10) {
    uint8_t n = patronLed - 10; uint32_t ciclo = n * 400UL + 1600, f = t % ciclo;
    on = f < n * 400UL && (f % 400) < 200;
  }
  digitalWrite(PIN_LED, on);
}
const char *const TEXTO_ERROR[] = { "", "los motores no se mueven (interruptor, bateria, 12 V)",
  "potenciometro del hombro", "potenciometro del codo", "base: motor o encoder", "final de carrera",
  "cables cruzados", "no sostiene / bloqueo / no llega", "arranque anterior cortado (caida de tension)" };
uint8_t pasoActual = 0;
void error(uint8_t codigo, const __FlashStringHelper *detalle, bool pararTodo) {
  if (pararTodo) { frenarTodo(); modo = FALLO; }
  if (!codigoError || codigo < codigoError) codigoError = codigo;
  patronLed = 10 + codigoError;
  reg.ultimoCodigo = codigo; reg.ultimoPaso = pasoActual; reg.enMarcha = 0;
  reg.programa = PROGRAMA; reg.detalle = (uint16_t)(uintptr_t)detalle; for (uint8_t k = 0; k < 3; k++) reg.qErr[k] = q[k];
  guardarReg();
  Serial.print(F("!! ERROR ")); Serial.print(codigo); Serial.print(F(": ")); Serial.println(TEXTO_ERROR[codigo]);
  Serial.print(F("   ")); Serial.println(detalle);
}

// ---------------------------------------------- ESPERAS QUE NO BLOQUEAN ------------------------------
// Durante una espera se sigue controlando el brazo, leyendo el puerto serie y alimentando el watchdog.
bool cancelado = false;
void ciclo();
void leerSerie();
uint32_t tControl = 0;
void tick() {                                       // ciclo de control cada 10 ms, se llame desde donde se llame
  wdt_reset(); actualizarLed();
  if (micros() - tControl >= 10000) { tControl += 10000; if (micros() - tControl > 50000) tControl = micros(); ciclo(); }
}
void esperar(uint32_t ms) {
  uint32_t t0 = millis();
  do { tick(); leerSerie(); } while (millis() - t0 < ms);
}

// ---------------------------------------------- PID Y VIGILANCIA --------------------------------------
float pid(uint8_t j) {
  float e = ref[j] - q[j];
  float vel = (q[j] - qAnt[j]) / DT; qAnt[j] = q[j];
  dFilt[j] += 0.3 * (-vel - dFilt[j]);
  float p = aj.kp[j] * e, d = aj.kd[j] * dFilt[j];
  float u = p + integ[j] + d;
  if (!(fabs(u) >= pwmMax[j]) || (u > 0) != (e > 0)) integ[j] += aj.ki[j] * e * DT;
  float imax = pwmMax[j] * 0.8;
  integ[j] = constrain(integ[j], -imax, imax);
  if (fabs(e) < TOL) return integ[j];
  u = p + integ[j] + d;
  return u + (u > 0 ? pwmMin[j] : -pwmMin[j]);
}
float proteger(uint8_t j, float u) {
  if (j == 0) {
    if (fc1() && u > 0) u = 0;                      // FC1 en el lado positivo
    if (fc2() && u < 0) u = 0;
    if (buscandoFinal) return u;                    // yendo a un final de carrera: sin límites blandos (los FC paran)
  }
  float c = j == 0 && homed ? 0 : qInicio[j], lim = j == 0 && homed ? LIM_BASE : LIM_REL;
  if (q[j] >= c + lim + 3 && u > 0) u = 0;
  if (q[j] <= c - lim - 3 && u < 0) u = 0;
  return u;
}
void vigilar(uint8_t j) {
  uint32_t ahora = millis();
  if (abs(uAplic[j]) >= pwmMax[j] * 9 / 10) {       // mucho PWM sin moverse
    if (!tSat[j]) { tSat[j] = ahora; qSat[j] = q[j]; }
    else if (ahora - tSat[j] > (j == 0 ? 4000UL : 1500UL)) {   // base lenta: más margen
      if (fabs(q[j] - qSat[j]) < 1.0) {
        frenar(j); error(7, F("base bloqueada"), false);
        return;
      }
      tSat[j] = ahora; qSat[j] = q[j];
    }
  } else tSat[j] = 0;
  if (ahora - tVent[j] >= 300) {                    // se mueve contra el motor
    float dq = q[j] - qVent[j];
    bool contra = abs(uAplic[j]) > pwmMax[j] / 2 && fabs(dq) > 2.0 && ((dq > 0) != (uAplic[j] > 0));
    reves[j] = contra ? reves[j] + 1 : 0;
    if (reves[j] >= 2) { frenar(j); error(6, F("la base gira al reves de su motor: repite con: test"), false); return; }
    tVent[j] = ahora; qVent[j] = q[j];
  }
  if (fabs(ref[j] - q[j]) > 15) {                  // se escapa: sentido aprendido mal, sensor patina o sin fuerza
    frenar(j);
    error(7, F("la base se escapa (>15 grados de donde deberia)"), false);
    return;
  }
  if (!moviendo[j] && fabs(ref[j] - q[j]) > 8) {    // no consigue sostener la postura
    if (!tLejos[j]) tLejos[j] = ahora;
    else if (ahora - tLejos[j] > 2000) { frenar(j); error(7, F("no consigue sostener la postura (sube PWM_MAX o revisa el PID)"), false); }
  } else tLejos[j] = 0;
}
void empezarASostener(uint8_t j) {
  leerSensores();
  ref[j] = objetivo[j] = qAnt[j] = q[j]; integ[j] = 0; dFilt[j] = 0; moviendo[j] = false;
  tSat[j] = 0; tLejos[j] = 0; tVent[j] = millis(); qVent[j] = q[j]; reves[j] = 0;
  sostener[j] = true;
}

// ---------------------------------------------- MOVIMIENTOS ---------------------------------------------
bool mover(uint8_t j, float delta) {
  if (j != 0) { Serial.println(F("! este programa solo mueve la base (hombro y codo quedan frenados)")); return false; }
  if (!sano[j]) { Serial.print(F("! ")); Serial.print(NOMBRE[j]); Serial.println(F(" sin comprobar: escribe test")); return false; }
  if (fabs(delta) > PASO_MAX) { Serial.println(F("! como mucho 45 grados por orden")); return false; }
  if (!sostener[j]) empezarASostener(j);
  modo = ACTIVO;
  float c = j == 0 && homed ? 0 : qInicio[j], lim = j == 0 && homed ? LIM_BASE : LIM_REL;
  float dest = objetivo[j] + delta;
  if (dest > c + lim || dest < c - lim) { Serial.println(F("! fuera de limites")); return false; }
  if (j == 0 && ((delta > 0 && fc1()) || (delta < 0 && fc2()))) { Serial.println(F("! final de carrera pulsado en ese sentido")); return false; }
  objetivo[j] = dest; moviendo[j] = true; dentro[j] = 0;
  tLimite[j] = millis() + (uint32_t)(fabs(dest - ref[j]) / aj.vel[j] * 1000) + 5000;
  Serial.print(F("-> ")); Serial.print(NOMBRE[j]); Serial.print(F(" a ")); Serial.println(dest, 1);
  return true;
}
void trayectoria(uint8_t j) {
  if (!moviendo[j]) return;
  float paso = aj.vel[j] * DT, e = objetivo[j] - ref[j];
  ref[j] = fabs(e) <= paso ? objetivo[j] : ref[j] + (e > 0 ? paso : -paso);
  if (j == 0 && ((fc1() && objetivo[0] > q[0]) || (fc2() && objetivo[0] < q[0]))) {
    ref[0] = objetivo[0] = q[0]; moviendo[0] = false; Serial.println(F("base: final de carrera, parada")); return;
  }
  bool cerca = fabs(q[j] - objetivo[j]) < TOL_LLEGADA;
  if (ref[j] == objetivo[j] && cerca) {
    if (++dentro[j] >= 20) { moviendo[j] = false; Serial.print(F("OK ")); Serial.print(NOMBRE[j]); Serial.print(F(" en ")); Serial.println(q[j], 1); }
  } else dentro[j] = 0;
  if ((int32_t)(millis() - tLimite[j]) > 0) {
    if (fabs(q[j] - objetivo[j]) < 3) { moviendo[j] = false; Serial.print(F("OK (aprox.) ")); Serial.print(NOMBRE[j]); Serial.print(F(" en ")); Serial.println(q[j], 1); }
    else { frenar(j); error(7, F("un movimiento no llega a tiempo"), false); }
  }
}
bool esperarMovimiento(uint8_t j) {                 // true si terminó bien
  while (moviendo[j] && sostener[j] && modo == ACTIVO && !cancelado) esperar(20);
  return sostener[j] && modo == ACTIVO && !cancelado;
}

// ---------------------------------------------- DIAGNÓSTICO SIN MOVER ----------------------------------
// Potenciómetro: con la resistencia interna de pull-up activada, un pin al aire sube a ~1023; uno conectado
// al cursor de un potenciómetro de 10k casi no cambia. Aquí solo AVISA: si falla, ese potenciómetro no se
// usa para detectar cables cruzados, pero la prueba de la base sigue.
bool comprobarPot(uint8_t k) {
  int sin = 0, con, mn = 1023, mx = 0;
  for (uint8_t i = 0; i < 8; i++) { analogRead(PIN_POT[k]); int v = analogRead(PIN_POT[k]); sin += v; mn = min(mn, v); mx = max(mx, v); delay(2); }
  sin /= 8;
  pinMode(PIN_POT[k], INPUT_PULLUP); delay(8); analogRead(PIN_POT[k]); con = analogRead(PIN_POT[k]); pinMode(PIN_POT[k], INPUT); delay(5);
  const __FlashStringHelper *nota = NULL;
  if (con > 1000 && sin < 990) nota = F("pata central al aire");
  else if (sin <= POT_MIN_OK) nota = F("lee 0");
  else if (sin >= POT_MAX_OK) nota = F("lee 1023");
  else if (mx - mn > 25) nota = F("mucho ruido");
  if (nota) {
    Serial.print(F("  aviso: pot ")); Serial.print(NOMBRE[k + 1]); Serial.print(F(": ")); Serial.print(nota);
    Serial.println(F(" (no se usara para detectar cables cruzados)"));
    return false;
  }
  potf[k] = sin;
  return true;
}
bool diagnosticoInicial() {
  bool ok = true;
  Serial.println(F("Diagnostico de cableado..."));
  bool f1 = fc1(), f2 = fc2();
  if (f1 && f2) { error(5, F("los dos finales de carrera leen pulsado: desconectados o sin GND (deben ir C a GND, NC al pin)"), false); ok = false; }
  else if (f1) { error(5, F("FC1 (A4) pulsado o desconectado: la base no se movera en +"), false); }
  else if (f2) { error(5, F("FC2 (D10) pulsado o desconectado: la base no se movera en -"), false); }
  potOk[0] = comprobarPot(0); potOk[1] = comprobarPot(1);
  Serial.print(F("  pot hombro ")); Serial.print(potCrudo[0]); Serial.print(F(", pot codo ")); Serial.print(potCrudo[1]);
  Serial.print(F(", FC1 ")); Serial.print(f1); Serial.print(F(", FC2 ")); Serial.println(f2);
  return ok;
}

// ---------------------------------------------- AUTOTEST DE LA BASE ------------------------------------
// Empujón + (T_TEST_MS), pausa, empujón -, pausa. Se miran también los potenciómetros que estén bien
// conectados para detectar cables cruzados, y se aprende el sentido del encoder.
float sensorCrudo(uint8_t j) { return crudo(j); }
// Empujón que va subiendo el PWM poco a poco desde pwmMin hasta que la articulación se mueve PULSO_GRADOS
// (o hasta PWM_TEST / T_TEST_MS). Devuelve el PWM al que se movió.
int pulso(uint8_t j, int8_t sentido, int pwmMax) {
  uint32_t t0 = millis(); leerSensores(); float c[3]; for (uint8_t k = 0; k < 3; k++) c[k] = crudo(k);
  int pwm = pwmMin[j];
  while (millis() - t0 < T_TEST_MS) {
    leerSensores();
    if (fabs(crudo(j) - c[j]) >= PULSO_GRADOS) break;
    bool otro = false;                                // si se mueve OTRA articulación (cables cruzados), cortar ya
    for (uint8_t k = 0; k < 3; k++) if (k != j && sensorUtil(k) && fabs(crudo(k) - c[k]) >= 2 * PULSO_GRADOS) otro = true;
    if (otro) break;
    if (j == 0 && ((sentido > 0 && fc1()) || (sentido < 0 && fc2()))) break;
    escribirMotor(j, sentido * pwm);
    esperar(10);
    pwm = min(pwm + 3, pwmMax);
  }
  escribirMotor(j, 0); uAplic[j] = 0;
  return pwm;
}
bool testMotor(uint8_t j) {
  float c0[3], c1[3], c2[3];
  leerSensores(); for (uint8_t k = 0; k < 3; k++) c0[k] = sensorCrudo(k);
  int tope = j == 0 ? min((int)PWM_TEST[0], (int)pwmMax[0]) : PWM_TEST[j];   // la base no pasa de su tope
  int p1 = pulso(j, 1, tope); esperar(300);
  leerSensores(); for (uint8_t k = 0; k < 3; k++) c1[k] = sensorCrudo(k);
  int p2 = pulso(j, -1, tope); esperar(300);
  leerSensores(); for (uint8_t k = 0; k < 3; k++) c2[k] = sensorCrudo(k);
  if (cancelado) return false;
  float mas = c1[j] - c0[j], menos = c2[j] - c1[j];
  Serial.print(F("  ")); Serial.print(NOMBRE[j]); Serial.print(F(": + ")); Serial.print(mas, 1); Serial.print(F(" / - ")); Serial.print(menos, 1);
  float otro = 0;
  for (uint8_t k = 0; k < 3; k++) if (k != j && sensorUtil(k)) {
    float d = fabs(c1[k] - c0[k]) + fabs(c2[k] - c1[k]);
    if (d > otro) otro = d;
  }
  Serial.print(F(" grados (otros sensores ")); Serial.print(otro, 1); Serial.print(F("), pwm + ")); Serial.print(p1);
  Serial.print(F(" / - ")); Serial.println(p2);
  float propio = fabs(mas) + fabs(menos);
  if (fabs(mas) > 15 || fabs(menos) > 15) { error(7, F("se ha movido demasiado en el autotest: baja PWM_TEST"), false); return false; }
  bool mismoLado = (mas > 0) == (menos > 0);      // solo deriva (gravedad sin motor): no cuenta como movimiento
  if (mismoLado && p1 >= tope && p2 >= tope) mas = menos = 0;   // PWM al máximo y solo cae: no hay 12 V
  propio = fabs(mas) + fabs(menos);
  if (propio < 1.0 || (mismoLado && fabs(mas) < 5 && fabs(menos) < 5)) {
    if (otro > 6.0) { error(6, F("el motor de la base mueve el hombro o el codo"), false); return false; }
    return false;                                   // no se movió nada: lo decide autotest()
  }
  if (otro > propio * 0.5 && otro > 6.0) { error(6, F("al mover un motor cambian dos sensores: revisa el cableado"), false); return false; }
  if (mismoLado) { error(7, F("solo se mueve hacia un lado (gravedad o atasco): revisa que gire libre"), false); return false; }
  sgn[j] = mas > 0 ? 1 : -1;
  // "arriba": a igual empujón, a favor de la gravedad se mueve bastante más (no se usa en la base)
  float a = fabs(mas), b = fabs(menos);
  if (j > 0 && p1 > p2 + 15) subir[j] = 1;
  else if (j > 0 && p2 > p1 + 15) subir[j] = -1;
  else if (j > 0 && a > 1.4 * b) subir[j] = -1;
  else if (j > 0 && b > 1.4 * a) subir[j] = 1;
  else subir[j] = SUBIR_DEF[j];
  sano[j] = true;
  empezarASostener(j);                              // a partir de aquí la articulación se sostiene
  modo = ACTIVO;
  return true;
}
// SOLO BASE: hombro y codo no se prueban ni se sostienen; quedan frenados.
bool autotest() {
  Serial.println(F("Autotest de la base (empujones cortos). Hombro y codo quedan FRENADOS: sujeta el brazo..."));
  patronLed = 2;
  frenarTodo();
  sano[0] = false;
  if (fc1() || fc2()) { Serial.println(F("! final de carrera pulsado: la base no se prueba")); return false; }   // ya avisado en el diagnóstico
  bool ok = testMotor(0);
  if (cancelado || modo == FALLO) return false;
  if (!ok && !codigoError) error(4, F("la base no se mueve o el encoder no da pulsos (mira C1/C2, VCC, el motor de la base y los 12 V de su DRV8871)"), false);
  for (uint8_t j = 0; j < 3; j++) qInicio[j] = q[j];
  return ok;
}

// ---------------------------------------------- SECUENCIA -------------------------------------------------
bool homing(bool volverACero);
bool irAFinal(int8_t sentido, float maxGiro);
bool aCero();
bool cuentaAtras(uint8_t s) {
  patronLed = 1;
  for (uint8_t i = s; i > 0 && !cancelado; i--) { Serial.print(i); Serial.print(' '); esperar(1000); }
  Serial.println();
  patronLed = 2;
  return !cancelado;
}
void secuencia() {
  cancelado = false; codigoError = 0; pasoActual = 0;
  Serial.println(F("SOLO BASE: homing a FC1, de FC1 a FC2 y vuelta, muy despacio. Hombro y codo frenados."));
  if (!autotest()) { Serial.println(F("Secuencia cancelada.")); return; }
  Serial.println(F("Autotest OK. La secuencia empieza en:"));
  if (!cuentaAtras(ESPERA2_S)) { Serial.println(F("Cancelada.")); return; }
  reg.enMarcha = 1; guardarReg();
  pasoActual = 7; if (!homing(false)) goto fin; esperar(1000);          // la base queda sobre FC1
  for (uint8_t v = 0; v < VIAJES; v++) {
    pasoActual = 1; if (!irAFinal(-1, RECORRIDO_MAX_GIRO)) goto fin;     // FC1 -> FC2
    Serial.print(F("recorrido de FC1 a FC2: ")); Serial.print(aj.ang_fc1 - q[0], 1); Serial.println(F(" grados"));
    esperar(1000);
    pasoActual = 2; if (!irAFinal(1, RECORRIDO_MAX_GIRO)) goto fin;      // FC2 -> FC1
    esperar(1000);
  }
  if (VOLVER_AL_CENTRO) { pasoActual = 6; if (!aCero()) goto fin; }
  pasoActual = 0;
fin:
  reg.enMarcha = 0; guardarReg();
  if (pasoActual == 0 && !codigoError) {
    reg.ultimoCodigo = 0; reg.ultimoPaso = 0; guardarReg();
    patronLed = 3; Serial.println(F("SECUENCIA TERMINADA. La base sigue sostenida; hombro y codo frenados."));
  } else if (cancelado) Serial.println(F("Secuencia cancelada."));
  else { Serial.print(F("Secuencia parada en el paso ")); Serial.println(pasoActual); }
}

// ---------------------------------------------- PWM MÍNIMO DE LA BASE ------------------------------------
// Orden "minimo": sube el PWM de la base de 1 en 1 (cada 150 ms) desde 15 hasta que el encoder cambia 0,5
// grados. Ese es el PWM más bajo que la mueve: se usa como mínimo, y el máximo queda 8 por encima, así cada
// tirón del motor es lo más lento posible.
void buscarMinimo() {
  frenar(0);
  if (fc1() && fc2()) { Serial.println(F("! los dos finales de carrera leen pulsado")); return; }
  int8_t s = fc1() ? -1 : 1;                        // hacia el lado libre
  Serial.println(F("minimo: subiendo el PWM de la base poco a poco hasta que se mueva..."));
  leerSensores(); float c[3]; for (uint8_t k = 0; k < 3; k++) c[k] = crudo(k);
  int pwm = 15; bool movido = false, otro = false;
  while (pwm <= 90 && !cancelado) {
    if ((s > 0 && fc1()) || (s < 0 && fc2())) break;
    escribirMotor(0, s * pwm);
    esperar(150);                                   // ciclo() no toca la base: está frenada (sin sostener)
    leerSensores();
    if (fabs(crudo(0) - c[0]) >= 0.5) { movido = true; break; }
    for (uint8_t k = 1; k < 3; k++) if (sensorUtil(k) && fabs(crudo(k) - c[k]) >= 2.0) otro = true;
    if (otro) break;                                // se mueve el hombro o el codo: cables cruzados, parar ya
    pwm++;
  }
  escribirMotor(0, 0); uAplic[0] = 0;
  if (cancelado) return;
  if (otro) { error(6, F("el motor de la base (D5/D7) mueve el hombro o el codo: su DRV8871 tiene conectado otro motor"), false); return; }
  if (!movido) { Serial.println(F("! el encoder de la base no ha cambiado ni con PWM 90: o se mueve otro motor (si se ha movido el hombro, el DRV8871 de D5/D7 tiene su motor), o falla el encoder (C1 D2, C2 D4, VCC 5 V) o faltan 12 V")); return; }
  pwmMin[0] = pwm; pwmMax[0] = pwm + 8;
  Serial.print(F("OK: la base empieza a moverse con PWM ")); Serial.println(pwm);
  Serial.print(F("   en uso: PWM minimo ")); Serial.print(pwmMin[0]); Serial.print(F(", maximo ")); Serial.println(pwmMax[0]);
  Serial.println(F("   Si se atasca: pwm base N (mas alto). Para dejarlo fijo, pon estos numeros en PWM_MIN y PWM_MAX."));
  if (sano[0]) empezarASostener(0);
}

// ---------------------------------------------- IR A UN FINAL DE CARRERA ----------------------------------
// Lleva la base en lazo cerrado hasta el final de carrera de ese lado (+1 = FC1, -1 = FC2): la referencia
// avanza despacio y el PID mueve la base detrás de ella (con la rampa de PWM de motor()). trayectoria() la
// para en cuanto pisa el final de carrera. Sin límites blandos mientras tanto: los paran los FC.
bool irAFinal(int8_t sentido, float maxGiro) {
  bool (*fcDestino)() = sentido > 0 ? fc1 : fc2;
  bool (*fcOrigen)()  = sentido > 0 ? fc2 : fc1;
  if (fcDestino()) { Serial.println(sentido > 0 ? F("base: ya esta sobre FC1") : F("base: ya esta sobre FC2")); return true; }
  Serial.println(sentido > 0 ? F("-> base hacia FC1 (despacio)...") : F("-> base hacia FC2 (despacio)..."));
  modo = ACTIVO;
  empezarASostener(0);                              // PID activo en la base, parte de error 0
  float velAnt = aj.vel[0]; aj.vel[0] = sentido > 0 && !homed ? VEL_HOMING : VEL_RECORRIDO;
  float ini = q[0], fin = q[0] + sentido * maxGiro;
  objetivo[0] = fin; moviendo[0] = true; dentro[0] = 0;
  tLimite[0] = millis() + (uint32_t)(maxGiro / aj.vel[0] * 1000) + 5000;
  buscandoFinal = true;
  bool origenSuelto = !fcOrigen();                  // si sale de un FC, ese FC debe soltarse y no volver a pisarse
  uint32_t t0 = millis();
  while (moviendo[0] && sostener[0] && !cancelado) {
    if (!fcOrigen()) origenSuelto = true;
    else if (origenSuelto) { frenar(0); error(5, F("ha pisado el final de carrera contrario (FC1 y FC2 cambiados, o el + de la base va al reves: invertir base)"), false); break; }
    if (millis() - t0 > 10000 && sentido * (q[0] - ini) < 1.0) { frenar(0); error(4, F("la base no avanza hacia el final de carrera (motor, encoder o sentido)"), false); break; }
    esperar(10);                                    // aquí ciclo() mueve la base con el PID
  }
  buscandoFinal = false; aj.vel[0] = velAnt;
  if (cancelado || !sostener[0]) { frenar(0); return false; }
  if (!fcDestino()) { frenar(0); error(5, F("ha girado el maximo sin encontrar el final de carrera (suelto o mal colocado). Para no enrollar cables, se para"), false); return false; }
  empezarASostener(0);                              // parada sobre el FC: la sostiene ahí
  Serial.print(F("OK base sobre ")); Serial.print(sentido > 0 ? F("FC1") : F("FC2")); Serial.print(F(" en ")); Serial.println(q[0], 1);
  return true;
}
// Lleva la base a 0 (centro) despacio, en pasos de como mucho PASO_MAX grados.
bool aCero() {
  float velAnt = aj.vel[0]; aj.vel[0] = VEL_RECORRIDO;
  bool ok = true;
  for (uint8_t i = 0; i < 6 && fabs(objetivo[0]) > 0.5; i++) {
    if (!mover(0, constrain(-objetivo[0], -PASO_MAX, PASO_MAX)) || !esperarMovimiento(0)) { ok = false; break; }
  }
  aj.vel[0] = velAnt;
  if (ok) Serial.println(F("base en 0"));
  return ok;
}

// ---------------------------------------------- HOMING DE LA BASE ----------------------------------------
// Busca FC1 a VEL_HOMING grados/s. Después, FC1 = ang_fc1 grados y, si se pide, la base vuelve a 0.
bool homing(bool volverACero) {
  if (!sano[0]) { Serial.println(F("! la base no esta comprobada: escribe test")); return false; }
  if (fc2()) { error(5, F("homing: FC2 pulsado o desconectado"), false); return false; }
  Serial.println(F("homing: la base gira en + hasta FC1..."));
  homed = false;
  if (!irAFinal(1, HOMING_MAX_GIRO)) return false;
  frenar(0);                                        // parado sobre FC1
  esperar(200); leerSensores();
  offBase += q[0] - aj.ang_fc1; leerSensores();     // desde aquí, la posición de FC1 vale ang_fc1 grados
  homed = true; empezarASostener(0);
  Serial.println(F("homing: FC1 encontrado"));
  if (volverACero && !aCero()) return false;
  return true;
}

// ---------------------------------------------- ESTADO Y ÓRDENES --------------------------------------
void imprimirEstado() {
  Serial.print(F("modo ")); Serial.print(modo); Serial.print(F(" (0 reposo, 1 activo, 3 fallo) | home ")); Serial.println(homed);
  for (uint8_t j = 0; j < 3; j++) {
    Serial.print(F("  ")); Serial.print(NOMBRE[j]); Serial.print(F(": ")); Serial.print(q[j], 1);
    Serial.print(F(" obj ")); Serial.print(objetivo[j], 1); Serial.print(F(" pwm ")); Serial.print(uAplic[j]);
    if (j == 0) Serial.print(sano[j] ? F(" ok") : F(" SIN COMPROBAR"));
    Serial.println(sostener[j] ? F(" sostenido") : F(" frenado"));
  }
  Serial.print(F("  enc ")); Serial.print(leerEnc()); Serial.print(F(" | pot hombro ")); Serial.print(potCrudo[0]);
  Serial.print(F(" | pot codo ")); Serial.print(potCrudo[1]); Serial.print(F(" | FC1 ")); Serial.print(fc1());
  Serial.print(F(" FC2 ")); Serial.print(fc2());
  Serial.print(F(" | pwm base min ")); Serial.print(pwmMin[0]); Serial.print(F(" max ")); Serial.println(pwmMax[0]);
}
void imprimirLog() {
  Serial.print(F("Arranques: ")); Serial.println(reg.arranques);
  if (!reg.ultimoCodigo) { Serial.println(F("Sin errores en la ultima secuencia")); return; }
  Serial.print(F("Ultimo error: ")); Serial.print(reg.ultimoCodigo); Serial.print(F(" (")); Serial.print(TEXTO_ERROR[reg.ultimoCodigo]);
  Serial.print(F(") en el paso ")); Serial.println(reg.ultimoPaso);
#ifdef __AVR__
  if (reg.programa == PROGRAMA && reg.detalle) { Serial.print(F("   detalle: ")); Serial.println((const __FlashStringHelper *)reg.detalle); }
  else Serial.println(F("   (detalle no disponible: el error lo guardo otro programa)"));
#endif
  Serial.print(F("   angulos al fallar: base ")); Serial.print(reg.qErr[0], 1); Serial.print(F(", hombro ")); Serial.print(reg.qErr[1], 1);
  Serial.print(F(", codo ")); Serial.println(reg.qErr[2], 1);
  Serial.println(F("Pasos: 0 diagnostico/autotest, 1 hacia FC2, 2 hacia FC1, 6 volver al centro, 7 homing"));
}
void ayuda() {
  Serial.println(F("SOLO BASE: hombro, codo y pinza no se mueven"));
  Serial.println(F("base N                       girar la base N grados (+ = eje del motor en sentido horario)"));
  Serial.println(F("x                            parar (frena los motores)"));
  Serial.println(F("secuencia                    autotest + homing + de FC1 a FC2 y vuelta (despacio)"));
  Serial.println(F("test                         diagnostico + autotest de la base (empezar a sostener)"));
  Serial.println(F("home                         homing de la base contra FC1"));
  Serial.println(F("minimo                       buscar el PWM mas bajo que mueve la base (y usarlo)"));
  Serial.println(F("pwm base N                   PWM maximo de la base (mas bajo = cada tiron mas lento)"));
  Serial.println(F("invertir base                cambiar el + de la base"));
  Serial.println(F("vel base N | pid base kp ki kd   velocidad (grados/s) y ganancias"));
  Serial.println(F("estado | log | guardar | defecto | ayuda"));
}
int articulacion(const char *s) { for (uint8_t j = 0; j < 3; j++) if (s && !strcmp(s, NOMBRE[j])) return j; return -1; }

bool ocupado = false;                               // hay una secuencia u homing en marcha
char pendiente[48]; bool hayPendiente = false;
void orden(char *l) {
  for (char *p = l; *p; p++) *p = tolower(*p);
  char *a = strtok(l, " \t"), *b = strtok(NULL, " \t"), *c = strtok(NULL, " \t"), *d = strtok(NULL, " \t"), *e = strtok(NULL, " \t");
  if (!a) return;
  if (!strcmp(a, "x") || !strcmp(a, "parar")) { cancelado = true; frenarTodo(); modo = REPOSO; Serial.println(F("OK PARADO (motores frenados)")); return; }
  if (ocupado) { cancelado = true; Serial.println(F("Cancelado.")); return; }
  int j = articulacion(a);
  if (j >= 0) { if (b) mover(j, atof(b)); return; }
  if (!strcmp(a, "estado") || !strcmp(a, "e")) { imprimirEstado(); return; }
  if (!strcmp(a, "log")) { imprimirLog(); return; }
  if (!strcmp(a, "ayuda") || !strcmp(a, "?")) { ayuda(); return; }
  if (!strcmp(a, "pinza")) { Serial.println(F("! este programa no mueve la pinza")); return; }
  if (!strcmp(a, "guardar")) { EEPROM.put(0, aj); Serial.println(F("OK guardado")); return; }
  if (!strcmp(a, "defecto")) { ajustesPorDefecto(); Serial.println(F("OK por defecto (sin guardar)")); return; }
  if (!strcmp(a, "secuencia") || !strcmp(a, "test") || !strcmp(a, "home") || !strcmp(a, "minimo")) {   // se ejecutan desde loop()
    strncpy(pendiente, a, sizeof(pendiente) - 1); hayPendiente = true; return;
  }
  int k = articulacion(b);
  if (!strcmp(a, "invertir") && k >= 0) { frenar(k); aj.inv[k] = !aj.inv[k]; sano[k] = false; if (k == 0) homed = false; Serial.println(F("OK. Repite: test")); return; }
  if (!strcmp(a, "pwm") && k == 0 && c) { pwmMax[0] = constrain(atoi(c), pwmMin[0] + 1, 255); Serial.print(F("OK PWM maximo de la base ")); Serial.println(pwmMax[0]); return; }
  if (!strcmp(a, "vel") && k >= 0 && c) { aj.vel[k] = constrain(atof(c), 0.2, VEL_TOPE); Serial.println(F("OK")); return; }
  if (!strcmp(a, "pid") && k >= 0 && e) { aj.kp[k] = atof(c); aj.ki[k] = atof(d); aj.kd[k] = atof(e); integ[k] = 0; Serial.println(F("OK")); return; }
  Serial.println(F("! orden no valida. Escribe: ayuda"));
}
void leerSerie() {
  static char buf[48]; static uint8_t n = 0;
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n' || ch == '\r') { if (n) { buf[n] = 0; orden(buf); n = 0; } }
    else if (n < sizeof(buf) - 1) buf[n++] = ch;
  }
}

// ---------------------------------------------- BUCLE DE CONTROL (100 Hz) -------------------------------
void ciclo() {
  leerSensores();
  if (modo != ACTIVO) return;
  if (!sostener[0]) return;                         // SOLO BASE: hombro y codo no entran en el control
  trayectoria(0);
  if (!sostener[0]) return;
  motor(0, proteger(0, pid(0)));
  vigilar(0);
}

void setup() {
  wdt_disable();
  for (uint8_t j = 0; j < 3; j++) {                 // motores FRENADOS antes que nada
    pinMode(PIN_IN1[j], OUTPUT); pinMode(PIN_IN2[j], OUTPUT);
    digitalWrite(PIN_IN1[j], HIGH); digitalWrite(PIN_IN2[j], HIGH);
  }
  pinMode(PIN_SERVO, OUTPUT); digitalWrite(PIN_SERVO, LOW);   // sin pulsos: el servo no se mueve ni vibra
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_ENC_A, INPUT_PULLUP); pinMode(PIN_ENC_B, INPUT_PULLUP);
  pinMode(PIN_FC1, INPUT_PULLUP); pinMode(PIN_FC2, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_A), isrEncoder, CHANGE);
  Serial.begin(115200);
  EEPROM.get(0, aj); if (aj.magia != MAGIA) ajustesPorDefecto();
  EEPROM.get(DIR_REG, reg); if (reg.magia != MAGIA_REG) { reg = Registro(); reg.magia = MAGIA_REG; }
  reg.arranques++;
  bool cortado = reg.enMarcha;
  reg.enMarcha = 0; guardarReg();
  wdt_enable(WDTO_250MS);
  Serial.println(F("\nBrazo SOLO BASE lenta (v3.2-b3). Escribe cualquier cosa para cancelar la secuencia automatica. 'ayuda' = ordenes"));
  if (cortado) {
    error(8, F("el arranque anterior se corto en mitad de la secuencia: probable caida de tension. Esta vez no se mueve; apaga y enciende para reintentar"), false);
    return;
  }
  for (uint8_t i = 0; i < 20; i++) { leerSensores(); delay(2); }
  bool ok = diagnosticoInicial();
  if (!ok) { Serial.println(F("Arregla el cableado: no se movera nada. Escribe 'test' para repetir.")); return; }
  if (!SECUENCIA_AUTO) { Serial.println(F("Listo. Escribe: test")); return; }
  Serial.println(F("Autotest de la base en:"));
  cancelado = false;
  while (Serial.available()) Serial.read();
  ocupado = true;
  if (cuentaAtras(ESPERA_S)) secuencia();
  else Serial.println(F("Cancelado: modo ordenes. Escribe: test"));
  ocupado = false;
}

void loop() {
  tick();
  leerSerie();
  if (hayPendiente) {
    hayPendiente = false; ocupado = true; cancelado = false;
    if (!strcmp(pendiente, "secuencia")) secuencia();
    else if (!strcmp(pendiente, "test")) { codigoError = 0; if (diagnosticoInicial()) { if (autotest()) Serial.println(F("Autotest OK: base sostenida")); } }
    else if (!strcmp(pendiente, "minimo")) buscarMinimo();
    else homing(true);
    ocupado = false;
  }
}
