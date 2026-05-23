//---Credenciais de Acesso a plataforma Blynk---//
#define BLYNK_PRINT Serial

#define WIFI_SSID "MarceloWifi"
#define WIFI_PASS "85872528"
#define endereco 0x27
#define colunasLCD 16
#define linhasLCD 2

// Wifi
#include <WiFi.h>
#include <WiFiClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Blynk lib
#include <BlynkSimpleEsp32.h>

const int pinoRele = 19;

const int pinoSensor = 4;
int ultimoEstadoSensor = -1;
int estadoAtualSensor = HIGH;

const int pinoBuzzer = 18;
const int resolucao = 8; // bits
const int frequenciaBuzzer = 1000;
unsigned long tempoAnteriorBuzzer = 0;
const long intervaloBuzzer = 300;
bool somAtivo = false;

LiquidCrystal_I2C lcd(endereco, colunasLCD, linhasLCD);

BLYNK_WRITE(V1) {

  int valorBotao = param.asInt();

  if(valorBotao == 1) {
    Serial.println(1);
    digitalWrite(pinoRele, HIGH);
  } else {
    Serial.println(0);
    digitalWrite(pinoRele, LOW);
  }

}

void setup() {
  
  Serial.begin(115200);

  pinMode(pinoRele, OUTPUT);
  digitalWrite(pinoRele, HIGH);

  ledcAttach(pinoBuzzer, frequenciaBuzzer, resolucao);

  pinMode(pinoSensor, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Ola, iniciando");
  lcd.setCursor(0, 1);
  lcd.print("sistema...");

  delay(3000);

  lcd.clear();

  lcd.print("Conectando ao");
  lcd.setCursor(0, 1);
  lcd.print("WiFi...");

  //Faz a conexão com o WiFi e conecta com o Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASS);
  
  lcd.clear();
  lcd.print("Conectado!!!");
  delay(3000);
  lcd.clear();
  lcd.print("Bem-vindo(a) a");
  lcd.setCursor(0, 1);
  lcd.print("MR Automacao");
  delay(5000);

}

void loop() {

  Blynk.run();

  int estadoAtualSensor = digitalRead(pinoSensor);

  if(estadoAtualSensor != ultimoEstadoSensor) {

    if(estadoAtualSensor == LOW) {
      
      // Fechada
      Blynk.virtualWrite(V2, 0);
      Serial.println("Porta fechada");

    } else {

      // Aberta
      Blynk.virtualWrite(V2, 1);
      Serial.println("Porta aberta");

    }

    ultimoEstadoSensor = estadoAtualSensor;

  }

  if(estadoAtualSensor == HIGH) {

    unsigned long tempoAtual = millis();

    if(tempoAtual - tempoAnteriorBuzzer >= intervaloBuzzer) {

      tempoAnteriorBuzzer = tempoAtual;

      somAtivo = !somAtivo;

      if(somAtivo) {
        ledcWriteTone(pinoBuzzer, frequenciaBuzzer);
      } else {
        ledcWrite(pinoBuzzer, 0);
      }

    }

  } else {

    ledcWrite(pinoBuzzer, 0);
  }

}