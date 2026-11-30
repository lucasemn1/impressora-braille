// Definição dos pinos
const int PIN_TRIG = 23;
const int PIN_ECHO = 22;

// Velocidade do som em cm/us
const float VELOCIDADE_SOM = 0.034;

void setup() {
  Serial.begin(115200);
  
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(18, OUTPUT);
  pinMode(19, OUTPUT);
  pinMode(21, OUTPUT);
}

void loop() {
  // Limpa o pino Trig por garantia
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  
  // Envia o pulso de 10 microsegundos para disparar o sensor
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  
  // Lê a duração do pulso no pino Echo (em microsegundos)
  long duracao = pulseIn(PIN_ECHO, HIGH);
  
  // Calcula a distância: D = (Tempo * Velocidade) / 2
  float distancia_cm = (duracao * VELOCIDADE_SOM) / 2.0;
  
  // Exibe a leitura no Monitor Serial
  Serial.print("Distancia: ");
  Serial.print(distancia_cm);
  Serial.println(" cm");

  if (distancia_cm <= 10) {
    digitalWrite(18, HIGH); // verde
  } else if (distancia_cm <= 20) {
    digitalWrite(19, HIGH); // amarelo
  } else if (distancia_cm <= 30) {
    digitalWrite(21, HIGH); // vermelho
  } else {
    digitalWrite(18, LOW);
    digitalWrite(19, LOW);
    digitalWrite(21, LOW);
  }
  
  // Aguarda 500ms antes da próxima leitura
  delay(500);
}