 int distancia = 0;

  long readUltrasonicDistance(int triggerPin, int echoPin)
{
  pinMode(triggerPin, OUTPUT);  // Clear the trigger (Limpar o gatilho)
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  // Sets the trigger pin to HIGH state for 10 microseconds (Define o pino de disparo para o estado ALTO por 10 microssegundos)
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);
  pinMode(echoPin, INPUT);
  // Reads pin echo pin, and returns the sound wave travel time in microseconds (Lê o pino de eco e retorna o tempo de viagem da onda sonora em microssegundos)
  return pulseIn(echoPin, HIGH);
  }

void setup() {
  Serial.begin(9600);
  pinMode(7, OUTPUT);
}

void loop() {
  distancia = 0.01723 * readUltrasonicDistance(13, 12);
  Serial.println(distancia);
  if (distancia < 30) {
    digitalWrite(7, HIGH);
  } else {
    digitalWrite(7, LOW);
  }
  delay(1000); //Wait for 1000 miliseconds(s)
}
