#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <time.h>
#include "config.h"

// ─── Inicializa WiFi e sincroniza horario ────────────
void wifiSetup() {
  Serial.printf("[WIFI] Conectando em %s", WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int tentativas = 0;
  while (WiFi.status() != WL_CONNECTED && tentativas < 20) {
    delay(500);
    Serial.print(".");
    tentativas++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n[WIFI] Conectado! IP: " + WiFi.localIP().toString());

    // Sincroniza o relogio com servidor NTP (internet)
    // Fuso horario de Brasilia: UTC-3 = -10800 segundos
    configTime(-10800, 0, "pool.ntp.org", "time.nist.gov");
    Serial.println("[WIFI] Sincronizando horario...");
    delay(2000);
  } else {
    Serial.println("\n[WIFI] ERRO: nao foi possivel conectar!");
  }
}

// ─── Retorna se WiFi esta conectado ─────────────────
bool wifiConectado() {
  return WiFi.status() == WL_CONNECTED;
}

// ─── Retorna data/hora atual formatada ───────────────
String getDataHora() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return "1970-01-01T00:00:00"; // fallback se nao sincronizou
  }
  char buffer[25];
  strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%S", &timeinfo);
  return String(buffer);
}

// ─── Monta e envia JSON para o backend ───────────────
bool enviarDados(float fluxo, float volume) {
  if (!wifiConectado()) {
    Serial.println("[HTTP] Sem WiFi, dados nao enviados");
    return false;
  }

  // Monta o JSON
  StaticJsonDocument<200> doc;
  doc["dispositivo"] = DEVICE_ID;
  doc["data_hora"]   = getDataHora();
  doc["fluxo_lpm"]   = round(fluxo * 100.0) / 100.0;   // 2 casas decimais
  doc["volume_litros"] = round(volume * 1000.0) / 1000.0; // 3 casas decimais
  doc["status"]      = "ok";

  String jsonString;
  serializeJson(doc, jsonString);
  Serial.println("[HTTP] Enviando: " + jsonString);

  // Envia via HTTP POST
  HTTPClient http;
  http.begin(API_URL);
  http.addHeader("Content-Type", "application/json");

  int httpCode = http.POST(jsonString);

  if (httpCode == 200 || httpCode == 201) {
    Serial.println("[HTTP] Enviado com sucesso! Codigo: " + String(httpCode));
    http.end();
    return true;
  } else {
    Serial.println("[HTTP] ERRO no envio. Codigo: " + String(httpCode));
    http.end();
    return false;
  }
}

#endif
