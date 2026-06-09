#include <LiquidCrystal.h>

const int pinoTemp = A0;
const int pinoLuz = A1;
const int pinoVibracao = A2;

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);
  lcd.print("Monitoramento");
  lcd.setCursor(0, 1);
  lcd.print("Capsula Espacial");
  delay(2000);
  lcd.clear();
}

void loop() {
  int valorTemp = analogRead(pinoTemp);
  float voltage = (valorTemp / 1024.0) * 5.0;
  float temperatura = (voltage - 0.5) * 100;
  
  int valorLuz = analogRead(pinoLuz);
  int porcentagemLuz = map(valorLuz, 0, 1023, 0, 100);
  
  int vibracao = analogRead(pinoVibracao);
  String nivelVibracao;
  
  if (vibracao < 150) nivelVibracao = "NORMAL";
  else if (vibracao < 700) nivelVibracao = "ALERTA";
  else nivelVibracao = "CRITICO";
  
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperatura, 1);
  lcd.print("C L:");
  lcd.print(porcentagemLuz);
  lcd.print("%");
  
  lcd.setCursor(0, 1);
  lcd.print("VIB:");
  lcd.print(nivelVibracao);
  lcd.print("   ");
  
  Serial.print("Temp: ");
  Serial.print(temperatura);
  Serial.print("C | Luz: ");
  Serial.print(porcentagemLuz);
  Serial.print("% | Vibracao: ");
  Serial.println(nivelVibracao);
  
  delay(1000);
}
