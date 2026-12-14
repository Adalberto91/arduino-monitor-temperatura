/*
  Monitor de Temperatura - projeto didatico de robotica
  Autor: Adalberto Santana (professor no SENAI Bahia)

  Circuito (ver README para o desenho completo):
    - Sensor LM35: VCC -> 5V, GND -> GND, saida -> pino A0
    - LED vermelho: anodo -> resistor 220 ohms -> pino 8, catodo -> GND
    - LED verde:    anodo -> resistor 220 ohms -> pino 9, catodo -> GND

  O LM35 entrega 10 mV por grau Celsius. O Arduino le de 0 a 1023
  para 0 a 5 V, entao: temperatura = leitura * 5.0 / 1023.0 * 100.0
*/

const int PINO_SENSOR = A0;
const int PINO_LED_ALERTA = 8;   // vermelho: quente demais
const int PINO_LED_OK = 9;       // verde: temperatura confortavel
const float LIMITE_ALERTA = 30.0; // graus Celsius - ajuste para a sua aula

void setup() {
  Serial.begin(9600);
  pinMode(PINO_LED_ALERTA, OUTPUT);
  pinMode(PINO_LED_OK, OUTPUT);
  Serial.println("Monitor de temperatura iniciado");
}

float lerTemperatura() {
  // Media de 10 leituras para suavizar o ruido do sensor
  long soma = 0;
  for (int i = 0; i < 10; i++) {
    soma += analogRead(PINO_SENSOR);
    delay(10);
  }
  float leituraMedia = soma / 10.0;
  float tensao = leituraMedia * 5.0 / 1023.0;
  return tensao * 100.0; // LM35: 10 mV por grau
}

void loop() {
  float temperatura = lerTemperatura();
  Serial.print("Temperatura: ");
  Serial.print(temperatura, 1);
  Serial.println(" C");
  if (temperatura >= LIMITE_ALERTA) {
    digitalWrite(PINO_LED_ALERTA, HIGH);
    digitalWrite(PINO_LED_OK, LOW);
    Serial.println("  ALERTA: acima do limite!");
  } else {
    digitalWrite(PINO_LED_ALERTA, LOW);
    digitalWrite(PINO_LED_OK, HIGH);
  }
  delay(1000); // uma leitura por segundo
}
