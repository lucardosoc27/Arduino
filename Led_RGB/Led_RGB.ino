// Definição dos pinos PWM (os que têm o símbolo ~ no Arduino)
int pinoVermelho = 11;
int pinoVerde = 10;
int pinoAzul = 9;

void setup() {
  pinMode(pinoVermelho, OUTPUT);
  pinMode(pinoVerde, OUTPUT);
  pinMode(pinoAzul, OUTPUT);
}

void loop() {
  // 1. Vermelho
  definirCor(255, 0, 0);
  delay(1000);

  // 2. Verde
  definirCor(0, 255, 0);
  delay(1000);

  // 3. Azul
  definirCor(0, 0, 255);
  delay(1000);

  // 4. Amarelo (Vermelho + Verde no máximo)
  definirCor(255, 255, 0);
  delay(1000);

  // 5. Branco (Todas as cores no máximo)
  definirCor(255, 255, 255);
  delay(1000);

  // 6. Magenta (Vermelho no máximo, com um pouco de Azul para o tom ideal)
  definirCor(255, 0, 100);
  delay(1000);
  
  // Apaga tudo por 1 segundo antes de recomeçar o ciclo
  definirCor(0, 0, 0);
  delay(1000);
}

// --- FUNÇÃO INTELIGENTE ---
// Ela recebe os valores e aplica na placa automaticamente
void definirCor(int valorVermelho, int valorVerde, int valorAzul) {
  analogWrite(pinoVermelho, valorVermelho);
  analogWrite(pinoVerde, valorVerde);
  analogWrite(pinoAzul, valorAzul);
}