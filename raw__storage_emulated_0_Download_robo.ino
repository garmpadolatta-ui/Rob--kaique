// Arduino Uno. Motores via ponte H L298N (pinos 5,6,9,10). Relé da luz no pino 7.
const int LUZ = 7, TV = 8;   // TV: por enquanto só pisca um LED no pino 8
unsigned long inicio = 0;

void motores(int a, int b, int c, int d) {
  digitalWrite(5, a); digitalWrite(6, b); digitalWrite(9, c); digitalWrite(10, d);
  inicio = millis();
}

void setup() {
  Serial.begin(9600);
  for (int p = 5; p <= 10; p++) pinMode(p, OUTPUT);
}

void loop() {
  if (millis() - inicio > 1000) motores(0, 0, 0, 0);  // para sozinho após 1 s
  if (!Serial.available()) return;
  switch (Serial.read()) {
    case 'F': motores(1, 0, 1, 0); break;
    case 'T': motores(0, 1, 0, 1); break;
    case 'E': motores(0, 1, 1, 0); break;
    case 'D': motores(1, 0, 0, 1); break;
    case 'P': motores(0, 0, 0, 0); break;
    case 'A': digitalWrite(LUZ, HIGH); break;  // alguns relés são invertidos
    case 'a': digitalWrite(LUZ, LOW); break;
    case 'V': digitalWrite(TV, HIGH); delay(300); digitalWrite(TV, LOW); break;
  }
}
