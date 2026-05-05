#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Configura o LCD para o endereço 0x27, com 16 colunas e 2 linhas
LiquidCrystal_I2C lcd(0x27, 16, 2); 

const int led = 8;
const int sensor_pin = A0;
int sensor;
const int threshold = 350;

void setup() {
  pinMode(led, OUTPUT);
  Serial.begin(9600);
  
  
  lcd.init();
  lcd.backlight();
  
  
  lcd.setCursor(0, 0); 
  lcd.print("Status do LED:");
}

void loop() {
  sensor = analogRead(sensor_pin);
  Serial.println(sensor);
  
  if(sensor < threshold) { 
    digitalWrite(led, HIGH);
    
   
    lcd.setCursor(0, 1); 
    lcd.print("LIGADO       "); 
  }
  else { // Está claro
    digitalWrite(led, LOW);
    
    
    lcd.setCursor(0, 1); 
    lcd.print("DESLIGADO    ");
  }
  
  delay(100);
}