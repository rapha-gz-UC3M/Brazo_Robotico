// Diagnóstico de componentes con encoder del codo. Arduino UNO R3 (ATmega328P).
// Monitor a 115200 baudios, nueva línea. Ver README.md antes de conectar.
// Por defecto, solo sensores, con batería, servo y motores desconectados.
// C1 del codo a A3, C2 a A5. Retirar joystick y bumper. FC1 sigue en A4.
// No aplica PID, homing ni límites. El cero es relativo y se pierde al reiniciar.
#if !defined(__AVR_ATmega328P__)
#error "Esta variante usa PCINT1 y el puerto C del ATmega328P del UNO R3."
#endif
#include <Arduino.h>
#include <util/atomic.h>
#include "EncoderCodo.h"
#include <Servo.h>

// Solo para recuperar las pruebas manuales originales tras validar el montaje.
// Nunca activar con un controlador compartido ni con fallos de alimentación.
constexpr bool ACTUADORES = false;

const uint8_t PIN_ENC_A = 2, PIN_ENC_B = 4, PIN_FC1 = A4, PIN_FC2 = 10, PIN_SERVO = 9;
const uint8_t PIN_POT[2] = { A0, A1 };              // hombro, codo
const uint8_t PIN_IN1[3] = { 5, 6, 3 };             // base, hombro, codo (con PWM)
const uint8_t PIN_IN2[3] = { 7, 11, A2 };           // sentido
const char *NOMBRE[3] = { "base", "hombro", "codo" };
const int PWM_LIMITE = 150;                         // PWM máximo que se deja usar en las pruebas
const uint16_t T_MOTOR_MS = 250;                    // duración de cada empujón
const float ENC_GRADOS = 360.0 / (22.0 * 131.0);    // grados de la base por cuenta del encoder

// Codo x4, con 11 ciclos por vuelta de motor, reductora 131:1 y engranajes 3:1.
// Aproximación hasta calibrar. La base sigue contando x2 y no usa el 3:1.
constexpr float GRADOS_CODO = 360.0f / (4.0f * 11 * 131 * 3);
volatile EncoderCodo codo;
volatile long enc = 0;
Servo servo; uint32_t tServo = 0;

uint8_t canalesCodo() {
  const uint8_t p = PINC; // Una sola lectura de A3 (PC3) y A5 (PC5).
  return ((p & _BV(PC3)) ? 2 : 0) | ((p & _BV(PC5)) ? 1 : 0);
}

ISR(PCINT1_vect) { codo.actualizar(canalesCodo()); }

void iniciarCodo() {
  pinMode(A3, INPUT_PULLUP);
  pinMode(A5, INPUT_PULLUP);
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    PCMSK1 = _BV(PCINT11) | _BV(PCINT13); // No incluir A4 (FC1).
    PCIFR = _BV(PCIF1);
    codo.anterior = canalesCodo();
    PCICR |= _BV(PCIE1);
  }
}

EncoderCodo leerCodo() {
  EncoderCodo copia;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    copia.anterior = codo.anterior;
    copia.cuentas = codo.cuentas;
    copia.cambiosC1 = codo.cambiosC1;
    copia.cambiosC2 = codo.cambiosC2;
    copia.saltos = codo.saltos;
  }
  return copia;
}

void ceroCodo() {
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    codo.cuentas = 0;
    codo.cambiosC1 = 0;
    codo.cambiosC2 = 0;
    codo.saltos = 0;
  }
}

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
  Serial.print(F("enc base ")); Serial.print(e); Serial.print(F(" (")); Serial.print(e * ENC_GRADOS, 1); Serial.print(F(" grados)"));
  Serial.print(F(" | pot hombro A0 ")); Serial.print(leerPot(0));
  Serial.print(F(" | pot codo A1 ")); Serial.print(leerPot(1));
  const EncoderCodo lectura = leerCodo();
  Serial.print(F(" | enc codo ")); Serial.print(lectura.cuentas);
  Serial.print(F(" (est. ")); Serial.print(lectura.cuentas * GRADOS_CODO, 2);
  Serial.print(F(" grados rel.) C1/C2="));
  Serial.print(lectura.anterior >> 1); Serial.print(lectura.anterior & 1);
  Serial.print(F(" cambios=")); Serial.print(lectura.cambiosC1);
  Serial.print('/'); Serial.print(lectura.cambiosC2);
  Serial.print(F(" saltos=")); Serial.print(lectura.saltos);
  Serial.print(F(" | FC1 ")); Serial.print(fcAlto(PIN_FC1) ? F("PULSADO o suelto") : F("libre"));
  Serial.print(F(" | FC2 ")); Serial.println(fcAlto(PIN_FC2) ? F("PULSADO o suelto") : F("libre"));
}

void probarMotor(uint8_t j, int pwm, uint16_t ms) {
  pwm = constrain(pwm, -PWM_LIMITE, PWM_LIMITE);
  long e0 = leerEnc(); int h0 = leerPot(0), c0 = leerPot(1);
  Serial.print(F("-> ")); Serial.print(NOMBRE[j]); Serial.print(F(" con PWM ")); Serial.print(pwm);
  Serial.print(F(" durante ")); Serial.print(ms); Serial.println(F(" ms"));
  const EncoderCodo antes = leerCodo();
  escribirMotor(j, pwm);
  const uint32_t inicio = millis();
  while (millis() - inicio < ms) {
    if (Serial.available()) {
      frenarTodo();
      while (Serial.available()) Serial.read();
      Serial.println(F("Pulso cancelado por serie."));
      return;
    }
  }
  escribirMotor(j, 0);
  delay(250);
  const EncoderCodo despues = leerCodo();
  const long deltaCodo = despues.cuentas - antes.cuentas;
  long de = leerEnc() - e0; int dh = leerPot(0) - h0, dc = leerPot(1) - c0;
  Serial.print(F("   cambios: encoder base ")); Serial.print(de); Serial.print(F(" cuentas (")); Serial.print(de * ENC_GRADOS, 1);
  Serial.print(F(" grados) | pot hombro ")); Serial.print(dh); Serial.print(F(" | pot codo ")); Serial.println(dc);
  Serial.print(F("   enc codo ")); Serial.print(deltaCodo);
  Serial.print(F(" cuentas | saltos ")); Serial.println(despues.saltos - antes.saltos);
  const bool hayEncoder = labs(deltaCodo) >= 4 &&
      despues.cambiosC1 != antes.cambiosC1 && despues.cambiosC2 != antes.cambiosC2;
  if (j == 2 && !hayEncoder) Serial.println(F("   ! Encoder del codo sin movimiento concluyente."));
  bool base = labs(de) >= 10, hombro = abs(dh) >= 8, movCodo = abs(dc) >= 8 || hayEncoder;
  bool propio = j == 0 ? base : (j == 1 ? hombro : movCodo);
  bool otro = (j != 0 && base) || (j != 1 && hombro) || (j != 2 && movCodo);
  if (propio && !otro) Serial.println(F("   OK: ha cambiado el sensor de esta articulacion"));
  else if (otro) Serial.println(F("   !! ha cambiado el sensor de OTRA articulacion: cables cruzados (o ese sensor sin conectar y con ruido)"));
  else Serial.println(F("   ! no ha cambiado su sensor: mira si el motor se ha movido. Si se movio, falla el sensor; si no, revisa cableado y mecanica sin tension"));
}

void moverServo(int ang) {
  ang = constrain(ang, 0, 180);
  servo.write(ang);
  if (!servo.attached()) servo.attach(PIN_SERVO);
  tServo = millis();
  Serial.print(F("-> servo a ")); Serial.println(ang);
}

void ayuda() {
  Serial.println(F("e | ver (cualquier tecla para parar) | cero codo | x | ayuda"));
  if (!ACTUADORES) { Serial.println(F("SOLO SENSORES. Motor y servo bloqueados.")); return; }
  Serial.println(F("Ordenes: e | ver | motor base|hombro|codo N [ms] (N de -150 a 150; ms hasta 3000) | servo N | x"));
  Serial.println(F("Empieza con PWM bajo (motor base 50) y sube de 10 en 10 hasta que se mueva."));
}

int articulacion(const char *s) { for (uint8_t j = 0; j < 3; j++) if (s && !strcmp(s, NOMBRE[j])) return j; return -1; }

void orden(char *l) {
  for (char *p = l; *p; p++) *p = tolower(*p);
  char *a = strtok(l, " \t"), *b = strtok(NULL, " \t"), *c = strtok(NULL, " \t"), *d = strtok(NULL, " \t");
  if (!a) return;
  if (!strcmp(a, "ayuda")) { ayuda(); return; }
  if (!strcmp(a, "cero") && b && !strcmp(b, "codo")) {
    ceroCodo(); Serial.println(F("Cero relativo del codo. Sin homing.")); return;
  }
  if (!strcmp(a, "x") && !ACTUADORES) { Serial.println(F("Solo sensores.")); return; }
  if (!strcmp(a, "x")) { frenarTodo(); if (servo.attached()) { servo.detach(); digitalWrite(PIN_SERVO, LOW); } Serial.println(F("OK frenado")); return; }
  if (!strcmp(a, "e")) { estado(); return; }
  if (!strcmp(a, "ver")) {
    while (Serial.available()) Serial.read();
    while (!Serial.available()) { estado(); delay(200); }
    while (Serial.available()) Serial.read();
    Serial.println(F("(parado)"));
    return;
  }
  if (!ACTUADORES) { ayuda(); return; }
  if (!strcmp(a, "motor")) {
    int j = articulacion(b);
    if (j >= 0 && c) { uint16_t ms = d ? (uint16_t)constrain(atol(d), 50L, 3000L) : T_MOTOR_MS; probarMotor(j, atoi(c), ms); return; }
  }
  if (!strcmp(a, "servo") && b) { moverServo(atoi(b)); return; }
  Serial.println(F("! orden no valida"));
  ayuda();
}

void setup() {
  if (ACTUADORES) for (uint8_t j = 0; j < 3; j++) { // motores FRENADOS antes que nada
    pinMode(PIN_IN1[j], OUTPUT); pinMode(PIN_IN2[j], OUTPUT);
    digitalWrite(PIN_IN1[j], HIGH); digitalWrite(PIN_IN2[j], HIGH);
  }
  if (ACTUADORES) { pinMode(PIN_SERVO, OUTPUT); digitalWrite(PIN_SERVO, LOW); }
  pinMode(PIN_ENC_A, INPUT_PULLUP); pinMode(PIN_ENC_B, INPUT_PULLUP);
  pinMode(PIN_FC1, INPUT_PULLUP); pinMode(PIN_FC2, INPUT_PULLUP);
  iniciarCodo();
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_A), isrEncoder, CHANGE);
  Serial.begin(115200);
  Serial.println(F("\nPrueba de componentes + encoder de codo x4 (A3/A5)."));
  ayuda();
}

void loop() {
  static char buf[40]; static uint8_t n = 0;
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n' || ch == '\r') { if (n) { buf[n] = 0; orden(buf); n = 0; } }
    else if (n < sizeof(buf) - 1) buf[n++] = ch;
  }
  if (ACTUADORES && servo.attached() && millis() - tServo > 1500) { servo.detach(); digitalWrite(PIN_SERVO, LOW); }   // soltar: no consume
}
