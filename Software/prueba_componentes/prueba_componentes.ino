  // =====================================================================================================
//  prueba_componentes.ino  -  Probar el cableado del brazo pieza a pieza (UC3M). Mismos pines que brazo_prueba.
//
//  NO MUEVE NADA AL ENCENDER: los tres motores arrancan frenados y el servo sin señal.
//  Monitor Serie a 115200 baudios, "Nueva línea". Órdenes:
//    e              estado una vez: encoder de la base, potenciómetros y finales de carrera
//    ver            estado 5 veces por segundo (escribe cualquier cosa para parar)
//    motor J N [ms] motor J (base, hombro o codo) con PWM N (-150..150) durante 250 ms (o ms, hasta 3000), y frena.
//                   Dice qué sensor ha cambiado: así se ve si motor, controlador y sensor van juntos.
//    servo N        servo de la pinza a N grados (0..180); a los 1,5 s se suelta
//    x              frenar todo
//
//  Pines (DRV8871):
//    Base:   IN1 D5,  IN2 D7      Encoder C1 D2, C2 D4      Finales de carrera (NC): FC1 A4, FC2 D10
//    Hombro: IN1 D6,  IN2 D11     Potenciómetro A0
//    Codo:   IN1 D3,  IN2 A2      Potenciómetro A1          Servo: D9
// =====================================================================================================
#include <Servo.h>

const uint8_t PIN_ENC_A = 2, PIN_ENC_B = 4, PIN_FC1 = A4, PIN_FC2 = 10, PIN_SERVO = 9;
const uint8_t PIN_POT[2] = { A0, A1 };              // hombro, codo
const uint8_t PIN_IN1[3] = { 5, 6, 3 };             // base, hombro, codo (con PWM)
const uint8_t PIN_IN2[3] = { 7, 11, A2 };           // sentido
const char *NOMBRE[3] = { "base", "hombro", "codo" };
const int PWM_LIMITE = 150;                         // PWM máximo que se deja usar en las pruebas
const uint16_t T_MOTOR_MS = 250;                    // duración de cada empujón
const float ENC_GRADOS = 360.0 / (22.0 * 131.0);    // grados de la base por cuenta del encoder

volatile long enc = 0;
Servo servo; uint32_t tServo = 0;

void isrEncoder() {
  bool a = PIND & (1 << 2), b = PIND & (1 << 4);    // D2 y D4
  enc += (a == b) ? 1 : -1;
}
long leerEnc() { noInterrupts(); long e = enc; interrupts(); return e; }
int leerPot(uint8_t k) { analogRead(PIN_POT[k]); return analogRead(PIN_POT[k]); }
// Finales de carrera en NC (C a GND, NC al pin): sin pulsar lee LOW; pulsado, o cable suelto, lee HIGH.
bool fcAlto(uint8_t pin) { return digitalRead(pin) == HIGH; }

// DRV8871: pwm > 0 un sentido, pwm < 0 el otro, pwm = 0 FRENO (IN1 = IN2 = 1).
void escribirMotor(uint8_t j, int pwm) {
  pwm = constrain(pwm, -255, 255);
  if (pwm == 0)     { digitalWrite(PIN_IN2[j], HIGH); analogWrite(PIN_IN1[j], 255); }
  else if (pwm > 0) { digitalWrite(PIN_IN2[j], LOW);  analogWrite(PIN_IN1[j], pwm); }
  else              { digitalWrite(PIN_IN2[j], HIGH); analogWrite(PIN_IN1[j], 255 + pwm); }
}
void frenarTodo() { for (uint8_t j = 0; j < 3; j++) escribirMotor(j, 0); }

void estado() {
  long e = leerEnc();
  Serial.print(F("enc ")); Serial.print(e); Serial.print(F(" (")); Serial.print(e * ENC_GRADOS, 1); Serial.print(F(" grados)"));
  Serial.print(F(" | pot hombro A0 ")); Serial.print(leerPot(0));
  Serial.print(F(" | pot codo A1 ")); Serial.print(leerPot(1));
  Serial.print(F(" | FC1 ")); Serial.print(fcAlto(PIN_FC1) ? F("PULSADO o suelto") : F("libre"));
  Serial.print(F(" | FC2 ")); Serial.println(fcAlto(PIN_FC2) ? F("PULSADO o suelto") : F("libre"));
}

void probarMotor(uint8_t j, int pwm, uint16_t ms) {
  pwm = constrain(pwm, -PWM_LIMITE, PWM_LIMITE);
  long e0 = leerEnc(); int h0 = leerPot(0), c0 = leerPot(1);
  Serial.print(F("-> ")); Serial.print(NOMBRE[j]); Serial.print(F(" con PWM ")); Serial.print(pwm);
  Serial.print(F(" durante ")); Serial.print(ms); Serial.println(F(" ms"));
  escribirMotor(j, pwm); delay(ms); escribirMotor(j, 0); delay(250);
  long de = leerEnc() - e0; int dh = leerPot(0) - h0, dc = leerPot(1) - c0;
  Serial.print(F("   cambios: encoder base ")); Serial.print(de); Serial.print(F(" cuentas (")); Serial.print(de * ENC_GRADOS, 1);
  Serial.print(F(" grados) | pot hombro ")); Serial.print(dh); Serial.print(F(" | pot codo ")); Serial.println(dc);
  bool base = labs(de) >= 10, hombro = abs(dh) >= 8, codo = abs(dc) >= 8;
  bool propio = j == 0 ? base : (j == 1 ? hombro : codo);
  bool otro = (j != 0 && base) || (j != 1 && hombro) || (j != 2 && codo);
  if (propio && !otro) Serial.println(F("   OK: ha cambiado el sensor de esta articulacion"));
  else if (otro) Serial.println(F("   !! ha cambiado el sensor de OTRA articulacion: cables cruzados (o ese sensor sin conectar y con ruido)"));
  else Serial.println(F("   ! no ha cambiado su sensor: mira si el motor se ha movido. Si se movio, falla el sensor; si no, sube el PWM o revisa 12 V, DRV8871 y bornes MOTOR"));
}

void moverServo(int ang) {
  ang = constrain(ang, 0, 180);
  servo.write(ang);
  if (!servo.attached()) servo.attach(PIN_SERVO);
  tServo = millis();
  Serial.print(F("-> servo a ")); Serial.println(ang);
}

void ayuda() {
  Serial.println(F("Ordenes: e | ver | motor base|hombro|codo N [ms] (N de -150 a 150; ms hasta 3000) | servo N | x"));
  Serial.println(F("Empieza con PWM bajo (motor base 50) y sube de 10 en 10 hasta que se mueva."));
}

int articulacion(const char *s) { for (uint8_t j = 0; j < 3; j++) if (s && !strcmp(s, NOMBRE[j])) return j; return -1; }

void orden(char *l) {
  for (char *p = l; *p; p++) *p = tolower(*p);
  char *a = strtok(l, " \t"), *b = strtok(NULL, " \t"), *c = strtok(NULL, " \t"), *d = strtok(NULL, " \t");
  if (!a) return;
  if (!strcmp(a, "x")) { frenarTodo(); if (servo.attached()) { servo.detach(); digitalWrite(PIN_SERVO, LOW); } Serial.println(F("OK frenado")); return; }
  if (!strcmp(a, "e")) { estado(); return; }
  if (!strcmp(a, "ver")) {
    while (Serial.available()) Serial.read();
    while (!Serial.available()) { estado(); delay(200); }
    while (Serial.available()) Serial.read();
    Serial.println(F("(parado)"));
    return;
  }
  if (!strcmp(a, "motor")) {
    int j = articulacion(b);
    if (j >= 0 && c) { uint16_t ms = d ? (uint16_t)constrain(atol(d), 50L, 3000L) : T_MOTOR_MS; probarMotor(j, atoi(c), ms); return; }
  }
  if (!strcmp(a, "servo") && b) { moverServo(atoi(b)); return; }
  Serial.println(F("! orden no valida"));
  ayuda();
}

void setup() {
  for (uint8_t j = 0; j < 3; j++) {                 // motores FRENADOS antes que nada
    pinMode(PIN_IN1[j], OUTPUT); pinMode(PIN_IN2[j], OUTPUT);
    digitalWrite(PIN_IN1[j], HIGH); digitalWrite(PIN_IN2[j], HIGH);
  }
  pinMode(PIN_SERVO, OUTPUT); digitalWrite(PIN_SERVO, LOW);   // sin pulsos: el servo no se mueve
  pinMode(PIN_ENC_A, INPUT_PULLUP); pinMode(PIN_ENC_B, INPUT_PULLUP);
  pinMode(PIN_FC1, INPUT_PULLUP); pinMode(PIN_FC2, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_A), isrEncoder, CHANGE);
  Serial.begin(115200);
  Serial.println(F("\nPrueba de componentes. No se mueve nada hasta que des una orden."));
  ayuda();
}

void loop() {
  static char buf[40]; static uint8_t n = 0;
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n' || ch == '\r') { if (n) { buf[n] = 0; orden(buf); n = 0; } }
    else if (n < sizeof(buf) - 1) buf[n++] = ch;
  }
  if (servo.attached() && millis() - tServo > 1500) { servo.detach(); digitalWrite(PIN_SERVO, LOW); }   // soltar: no consume
}
