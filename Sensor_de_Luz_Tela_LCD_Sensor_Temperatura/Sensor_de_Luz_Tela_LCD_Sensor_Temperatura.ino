#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); 

const int led = 8;
const int sensor_pin = A0;
int sensor;
const int threshold = 350; 

#define DHTPIN 7    
#define DHTTYPE DHT11 
DHT dht(DHTPIN, DHTTYPE);

unsigned long tempoAnterior = 0;
const long intervaloDHT = 2000; 

void setup() {
  pinMode(led, OUTPUT);
  Serial.begin(9600);
  
  lcd.init();
  lcd.backlight();
  
  dht.begin(); 
  
  lcd.setCursor(0, 0);
  lcd.print("Iniciando...");
  delay(1000);
}

void loop() {
  sensor = analogRead(sensor_pin);
  
  if(sensor < threshold) { 
    digitalWrite(led, HIGH);
    lcd.setCursor(0, 1); 
    lcd.print("Luz: LIGADA    "); 
  }
  else { // Está claro
    digitalWrite(led, LOW);
    lcd.setCursor(0, 1); 
    lcd.print("Luz: DESLIGADA ");
  }

  unsigned long tempoAtual = millis(); 
  
  if (tempoAtual - tempoAnterior >= intervaloDHT) {
    tempoAnterior = tempoAtual; 
    
    float temperatura = dht.readTemperature(); 
    float umidade = dht.readHumidity();     
    
    if (isnan(temperatura)) {
      lcd.setCursor(0, 0);
      lcd.print("Erro no sensor! ");
    } else {
      lcd.setCursor(0, 0);
      lcd.print("Temp: ");
      lcd.print((int)temperatura);
      lcd.print("C U:");
      lcd.print((int)umidade);
      lcd.print("%  "); 
    }
  }
}