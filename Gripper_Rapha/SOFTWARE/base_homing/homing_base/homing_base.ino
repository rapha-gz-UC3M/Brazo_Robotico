// =====================================================================================================
//  homing_base.ino  -  Homing de la base, y nada más (UC3M)
//
//  QUÉ HACE AL ENCENDER (tras una cuenta atrás de 3 s; escribir cualquier cosa la cancela):
//    1. Dos empujones cortos de la base (+ y -) para saber hacia dónde cuenta el encoder.
//    2. La base gira despacio (VEL_HOMING grados/s) hasta tocar FC1.
//    3. Ese punto pasa a valer ANG_FC1 grados y la base vuelve a 0.
//    4. La base se queda sostenida en 0 (LED lento).
//  El hombro y el codo NO se mueven: quedan FRENADOS todo el tiempo (sin PID). Deja el brazo apoyado o
//  vertical antes de encender.
//
//  MONITOR SERIE (115200, "Nueva línea"):  x = parar   |   home = repetir el homing   |   estado
//
//  LED (pin 13): rápido = cuenta atrás | fijo = trabajando | lento = terminado | N destellos = error N
//    4 = la base no se mueve o el encoder no da señal (C1 a D2, C2 a D4, VCC a 5 V)
//    5 = final de carrera (pulsado al empezar, FC2 pisado, o no encuentra FC1)
//    7 = la base se bloquea o no llega
// =====================================================================================================

// ---------------------------------------------- AJUSTES -----------------------------------------------
const float   VEL_HOMING      = 4;                  // grados/s buscando FC1
const float   VEL_BASE        = 10;                 // grados/s volviendo a 0
const float   ANG_FC1         = 80;                 // grados de FC1 respecto al 0 de la base
const float   HOMING_MAX_GIRO = 150;                // si gira esto sin encontrar FC1: error (no enrollar cables)
const uint8_t ESPERA_S        = 3;

// ---------------------------------------------- CONTROL DE LA BASE (no hace falta tocarlo) -----------
const float   KP = 6, KI = 4, KD = 0.25;
const int16_t PWM_MAX = 110, PWM_MIN = 35, PWM_PRUEBA = 90, PWM_RAMPA = 8;
const float   TOL = 0.8, TOL_LLEGADA = 1.5, DT = 0.01;
const float   ENC_CUENTAS_VUELTA = 22.0 * 131.0;    // 11 pulsos x 2 flancos x reductora 1:131

// ---------------------------------------------- PINES -------------------------------------------------
const uint8_t PIN_ENC_A = 2, PIN_ENC_B = 4, PIN_FC1 = 3, PIN_FC2 = 10, PIN_SERVO = 9, PIN_LED = 13;
const uint8_t PIN_IN1[3] = { 5, 6, 11 };            // base, hombro, codo
const uint8_t PIN_IN2[3] = { 7, 12, A2 };

// ---------------------------------------------- ESTADO ------------------------------------------------
volatile long enc = 0;
int8_t sgnEnc = 1;
float offBase = 0, q, ref, obj, qAnt, integ, dFilt, vel = VEL_BASE, qSat;
int16_t uAplic = 0;
bool activo = false, moviendo = false, homed = false, buscando = false, fallo = false, cancelado = false;
uint16_t dentro = 0;
uint32_t tLimite = 0, tSat = 0;
uint8_t patronLed = 0;

// ---------------------------------------------- SENSORES Y MOTOR --------------------------------------
void isrEncoder() { bool a = PIND & (1 << 2), b = PIND & (1 << 4); enc += (a == b) ? 1 : -1; }
void leerBase() { noInterrupts(); long e = enc; interrupts(); q = sgnEnc * e * 360.0 / ENC_CUENTAS_VUELTA - offBase; }
bool fc1() { return digitalRead(PIN_FC1) == HIGH; } // NC: HIGH = pulsado (o cable suelto)
bool fc2() { return digitalRead(PIN_FC2) == HIGH; }

void escribirMotor(uint8_t m, int pwm) {            // pwm = 0: FRENO
  pwm = constrain(pwm, -255, 255);
  if (pwm == 0)     { digitalWrite(PIN_IN2[m], HIGH); analogWrite(PIN_IN1[m], 255); }
  else if (pwm > 0) { digitalWrite(PIN_IN2[m], LOW);  analogWrite(PIN_IN1[m], pwm); }
  else              { digitalWrite(PIN_IN2[m], HIGH); analogWrite(PIN_IN1[m], 255 + pwm); }
}
void frenarBase() { uAplic = 0; activo = false; moviendo = false; escribirMotor(0, 0); }

// ---------------------------------------------- LED Y ERRORES -----------------------------------------
void actualizarLed() {
  uint32_t t = millis(); bool on = false;
  if (patronLed == 1) on = (t / 100) % 2;
  else if (patronLed == 2) on = true;
  else if (patronLed == 3) on = (t / 1000) % 2;
  else if (patronLed > 10) { uint8_t n = patronLed - 10; uint32_t c = n * 400UL + 1600, f = t % c; on = f < n * 400UL && (f % 400) < 200; }
  digitalWrite(PIN_LED, on);
}
void error(uint8_t codigo, const __FlashStringHelper *texto) {
  frenarBase(); fallo = true; patronLed = 10 + codigo;
  Serial.print(F("!! ERROR ")); Serial.print(codigo); Serial.print(F(": ")); Serial.println(texto);
}

// ---------------------------------------------- CONTROL (100 Hz) --------------------------------------
void ciclo() {
  leerBase();
  if (!activo) return;
  // trayectoria: la referencia avanza a "vel" grados/s hacia el objetivo
  if (moviendo) {
    float paso = vel * DT, e = obj - ref;
    ref = fabs(e) <= paso ? obj : ref + (e > 0 ? paso : -paso);
    if ((fc1() && obj > q) || (fc2() && obj < q)) { ref = obj = q; moviendo = false; }   // final de carrera: parar
    else if (ref == obj && fabs(q - obj) < TOL_LLEGADA) { if (++dentro >= 20) moviendo = false; }
    else dentro = 0;
    if (moviendo && (int32_t)(millis() - tLimite) > 0) {
      if (fabs(q - obj) < 3) moviendo = false; else { error(7, F("la base no llega a tiempo")); return; }
    }
  }
  // PID
  float e = ref - q, v = (q - qAnt) / DT; qAnt = q;
  dFilt += 0.3 * (-v - dFilt);
  float p = KP * e, d = KD * dFilt, u = p + integ + d;
  if (fabs(u) < PWM_MAX || (u > 0) != (e > 0)) integ += KI * e * DT;
  integ = constrain(integ, -PWM_MAX * 0.8, PWM_MAX * 0.8);
  if (fabs(e) < TOL) u = integ;
  else { u = p + integ + d; u += u > 0 ? PWM_MIN : -PWM_MIN; }
  // protecciones
  if (fc1() && u > 0) u = 0;
  if (fc2() && u < 0) u = 0;
  int pwm = constrain((int)u, -PWM_MAX, PWM_MAX);
  pwm = constrain(pwm, uAplic - PWM_RAMPA, uAplic + PWM_RAMPA);
  uAplic = pwm;
  escribirMotor(0, pwm);
  // vigilancia
  if (fabs(ref - q) > 15) { error(7, F("la base se escapa (mas de 15 grados de donde deberia)")); return; }
  if (abs(uAplic) >= PWM_MAX * 9 / 10) {
    if (!tSat) { tSat = millis(); qSat = q; }
    else if (millis() - tSat > 1500) { if (fabs(q - qSat) < 1.0) { error(7, F("la base esta bloqueada")); return; } tSat = millis(); qSat = q; }
  } else tSat = 0;
}

// ---------------------------------------------- ESPERAS -----------------------------------------------
void leerSerie();
uint32_t tControl = 0;
void tick() {
  actualizarLed();
  if (micros() - tControl >= 10000) { tControl += 10000; if (micros() - tControl > 50000) tControl = micros(); ciclo(); }
}
void esperar(uint32_t ms) { uint32_t t0 = millis(); do { tick(); leerSerie(); } while (millis() - t0 < ms); }

void sostener() { leerBase(); ref = obj = qAnt = q; integ = dFilt = 0; uAplic = 0; tSat = 0; moviendo = false; activo = true; }
void irA(float ang, float v) {
  vel = v; obj = ang; moviendo = true; dentro = 0;
  tLimite = millis() + (uint32_t)(fabs(ang - ref) / v * 1000) + 5000;
}
bool esperarMovimiento() { while (moviendo && activo && !fallo && !cancelado) esperar(20); return activo && !fallo && !cancelado; }

// ---------------------------------------------- 1. SENTIDO DEL ENCODER --------------------------------
// Empujón suave: sube el PWM hasta que la base gira 3 grados. Devuelve hacia dónde cuenta el encoder
// cuando el motor gira en + (+1 / -1), o 0 si no se ha movido.
int8_t empujon(int8_t s) {
  leerBase();
  float q0 = q; int pwm = PWM_MIN; int8_t r = 0; uint32_t t0 = millis();
  while (millis() - t0 < 800) {
    leerBase();
    if (fabs(q - q0) >= 3) { r = q > q0 ? 1 : -1; break; }
    if ((s > 0 && fc1()) || (s < 0 && fc2())) break;
    escribirMotor(0, s * pwm); esperar(10);
    pwm = min(pwm + 3, (int)PWM_PRUEBA);
  }
  escribirMotor(0, 0);
  return r * s;
}
bool comprobarBase() {
  Serial.println(F("1. Comprobando la base (dos empujones cortos)"));
  frenarBase();
  int8_t r1 = empujon(1); esperar(200);
  int8_t r2 = empujon(-1); esperar(200);
  if (cancelado) return false;
  if (!r1 || !r2 || r1 != r2) { error(4, F("la base no se mueve o el encoder no da pulsos")); return false; }
  sgnEnc *= r1;                                     // ahora: motor en + = el angulo aumenta
  sostener();
  return true;
}

// ---------------------------------------------- 2-3. HOMING -------------------------------------------
bool homing() {
  fallo = false; cancelado = false; patronLed = 2;
  if (fc1() || fc2()) { error(5, F("un final de carrera esta pulsado: separa la base a mano y repite")); return false; }
  if (!comprobarBase()) return false;
  Serial.println(F("2. Buscando FC1..."));
  homed = false; buscando = true;
  float ini = q, fin = q + HOMING_MAX_GIRO;
  irA(fin, VEL_HOMING);
  uint32_t t0 = millis();
  while (moviendo && activo && !fallo && !cancelado) {
    if (fc2()) { error(5, F("ha pisado FC2 (FC1 y FC2 cambiados?)")); break; }
    if (millis() - t0 > 3000 && q - ini < 1) { error(4, F("la base no avanza")); break; }
    esperar(10);
  }
  buscando = false;
  if (fallo || cancelado) return false;
  if (q > fin - 2) { error(5, F("ha girado HOMING_MAX_GIRO sin encontrar FC1")); return false; }
  frenarBase(); esperar(200); leerBase();
  offBase += q - ANG_FC1;                           // este punto vale ANG_FC1 grados
  homed = true; sostener();
  Serial.println(F("3. FC1 encontrado. Volviendo a 0..."));
  irA(0, VEL_BASE);
  if (!esperarMovimiento()) return false;
  patronLed = 3;
  Serial.print(F("HOMING TERMINADO: base en ")); Serial.print(q, 1); Serial.println(F(" grados (sostenida). 'home' = repetir"));
  return true;
}

// ---------------------------------------------- ÓRDENES -----------------------------------------------
bool pedirHome = false;
void orden(char *l) {
  for (char *p = l; *p; p++) *p = tolower(*p);
  if (!strcmp(l, "estado")) {
    Serial.print(F("base ")); Serial.print(q, 1); Serial.print(homed ? F(" (con home)") : F(" (sin home)"));
    Serial.print(activo ? F(" sostenida") : F(" frenada")); Serial.print(F(" | FC1 ")); Serial.print(fc1()); Serial.print(F(" FC2 ")); Serial.println(fc2());
  } else if (!strcmp(l, "home")) pedirHome = true;
  else if (!strcmp(l, "x")) { cancelado = true; frenarBase(); Serial.println(F("PARADO (base frenada)")); }
  else cancelado = true;                            // cualquier otra cosa: cancelar
}
void leerSerie() {
  static char buf[16]; static uint8_t n = 0;
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n' || ch == '\r') { if (n) { buf[n] = 0; orden(buf); n = 0; } }
    else if (n < sizeof(buf) - 1) buf[n++] = ch;
  }
}

void setup() {
  for (uint8_t m = 0; m < 3; m++) {                 // los tres motores FRENADOS (hombro y codo lo estarán siempre)
    pinMode(PIN_IN1[m], OUTPUT); pinMode(PIN_IN2[m], OUTPUT);
    digitalWrite(PIN_IN1[m], HIGH); digitalWrite(PIN_IN2[m], HIGH);
  }
  pinMode(PIN_SERVO, OUTPUT); digitalWrite(PIN_SERVO, LOW);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_ENC_A, INPUT_PULLUP); pinMode(PIN_ENC_B, INPUT_PULLUP);
  pinMode(PIN_FC1, INPUT_PULLUP); pinMode(PIN_FC2, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_A), isrEncoder, CHANGE);
  Serial.begin(115200);
  Serial.println(F("\nHOMING DE LA BASE. Hombro y codo frenados. Escribe algo para cancelar."));
  patronLed = 1;
  for (uint8_t i = ESPERA_S; i > 0 && !cancelado; i--) { Serial.print(i); Serial.print(' '); esperar(1000); }
  Serial.println();
  if (cancelado) { patronLed = 0; Serial.println(F("Cancelado. 'home' = empezar")); return; }
  homing();
}

void loop() {
  tick();
  leerSerie();
  if (pedirHome) { pedirHome = false; homing(); }
}
