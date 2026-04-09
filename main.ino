#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <time.h>

// --- DATELE TALE ---
const char* ssid = "YOUR_WIFI_NAME"; 
const char* password = "YOUR_WIFI_PASSWORD";
#define BOTtoken "YOUR_TELEGRAM_BOT_TOKEN"
#define CHAT_ID "YOUR_CHAT_ID"

const int sensorPin = A0;
const int ledRosu = D1;
const int ledVerde = D2;

const int pragUscat = 150;
const int pragPreaMult = 650;
int intensitateCurenta = 1023;

unsigned long ultimaVerificareMesaje = 0;
unsigned long ultimaAlertaAutomata = 0;
const unsigned long intervalAlerta = 3600000; // Trimite alerta automata maxim o data pe ora
int ultimaZiRaport = -1;

WiFiClientSecure client;
UniversalTelegramBot bot(BOTtoken, client);

void setup() {
  Serial.begin(115200);
  pinMode(ledRosu, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  
  client.setInsecure();
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { 
    delay(500); 
    Serial.print("."); 
  }

  configTime(2 * 3600, 3600, "pool.ntp.org"); 
  Serial.println("\nSistem Online!");
}

void loop() {
  time_t acum = time(nullptr);
  struct tm* p_tm = localtime(&acum);
  int ora = p_tm->tm_hour;
  int ziua = p_tm->tm_mday;

  // 1. Mod Noapte
  intensitateCurenta = (ora >= 22 || ora < 8) ? 100 : 1023;

  int valoare = analogRead(sensorPin);

  // 2. Logica LED-uri + Alerte Automate
  if (valoare < pragUscat) {
    // PREA USCAT
    analogWrite(ledRosu, intensitateCurenta);
    analogWrite(ledVerde, 0);
    
    if (millis() - ultimaAlertaAutomata > intervalAlerta) {
      bot.sendMessage(CHAT_ID, "⚠️ Alertă! Pământul este foarte uscat (" + String(valoare) + "). Udă-mă! 💧", "");
      ultimaAlertaAutomata = millis();
    }
  } 
  else if (valoare > pragPreaMult) {
    // PREA MULTĂ APĂ (Sirenă vizuală)
    analogWrite(ledRosu, intensitateCurenta);
    analogWrite(ledVerde, intensitateCurenta);
    delay(200);
    analogWrite(ledRosu, 0);
    analogWrite(ledVerde, 0);
    delay(200);

    if (millis() - ultimaAlertaAutomata > intervalAlerta) {
      bot.sendMessage(CHAT_ID, "🌊 Ajutor! Am prea multă apă (" + String(valoare) + ")! Mă înec! 🛑", "");
      ultimaAlertaAutomata = millis();
    }
  } 
  else {
    // TOTUL OK
    analogWrite(ledRosu, 0);
    analogWrite(ledVerde, intensitateCurenta);
  }

  // 3. Raport Zilnic (ora 10:00)
  if (ora == 10 && ziua != ultimaZiRaport) {
    bot.sendMessage(CHAT_ID, "📊 Raport de dimineață: Umiditatea este " + String(valoare) + ". Totul sub control! ✅", "");
    ultimaZiRaport = ziua;
  }

  // 4. Comanda /stare
  if (millis() - ultimaVerificareMesaje > 3000) {
    int numereMesajeNoi = bot.getUpdates(bot.last_message_received + 1);
    while (numereMesajeNoi) {
      String text = bot.messages[0].text;
      if (text == "/stare") {
        String stareText = "Senzor: " + String(valoare);
        if (valoare < pragUscat) stareText += "\nStatus: Sete extremă! 🏜️";
        else if (valoare > pragPreaMult) stareText += "\nStatus: Inundație! 🌊";
        else stareText += "\nStatus: Perfect! ✨";
        bot.sendMessage(CHAT_ID, stareText, "");
      }
      numereMesajeNoi = bot.getUpdates(bot.last_message_received + 1);
    }
    ultimaVerificareMesaje = millis();
  }

  delay(500); 
}
