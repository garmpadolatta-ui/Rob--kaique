// Robô do Kaique. Servos: braços nos pinos 3 e 5, pernas nos pinos 6 e 9.
#include <Servo.h>
Servo s[4];
const int pinos[4] = {3, 5, 6, 9};
const int LUZ = 7, VENT = 8;

void posicao(int bracos, int pernas) {
  s[0].write(bracos); s[1].write(180 - bracos);
  s[2].write(pernas); s[3].write(pernas);
}

void setup() {
  Serial.begin(9600);
  pinMode(LUZ, OUTPUT); pinMode(VENT, OUTPUT);
  for (int i = 0; i < 4; i++) s[i].attach(pinos[i]);
  posicao(90, 90);
}

void loop() {
  if (!Serial.available()) return;
  char c = Serial.read();
  if (c == 'A') digitalWrite(LUZ, HIGH);
  if (c == 'a') digitalWrite(LUZ, LOW);
  if (c == 'Q') digitalWrite(VENT, HIGH);
  if (c == 'q') digitalWrite(VENT, LOW);
  if (c == 'M' || c == 'F') {          // mexe braços e pernas
    for (int i = 0; i < 3; i++) {
      posicao(45, 75); delay(400);
      posicao(135, 105); delay(400);
    }
    posicao(90, 90);
  }
}
