// ═══════════════════════════════════════════════════════
//  Monitor de Consumo de Agua — TCC
//  Hardware: ESP32 + YF-S201 + OLED SSD1306 0.96"
//
//  Bibliotecas necessarias (instalar no Arduino IDE):
//    - Adafruit SSD1306
//    - Adafruit GFX Library
//    - ArduinoJson
// ═══════════════════════════════════════════════════════

#include "config.h"
#include "sensor.h"
#include "display.h"
#include "wifi_manager.h"

unsigned long ultimoEnvio = 0;  // controle do intervalo de envio

// ─── SETUP: roda uma vez ao ligar ───────────────────
void setup() {
  Serial.begin(115200);
  Serial.println("\n[SISTEMA] Iniciando monitor de agua...");

  // 1. Inicializa display
  displaySetup();

  // 2. Conecta WiFi (mostra status no display)
  displayWifi("Conectando...");
  wifiSetup();

  if (wifiConectado()) {
    displayWifi("Conectado!");
    delay(1000);
  } else {
    displayErro("Sem WiFi\nDados so locais");
    delay(2000);
  }

  // 3. Inicializa sensor
  sensorSetup();

  Serial.println("[SISTEMA] Tudo pronto!\n");
}

// ─── LOOP: roda continuamente ────────────────────────
void loop() {
  // Atualiza leitura do sensor a cada 1 segundo
  sensorAtualizar();

  // Pega os valores atuais
  float fluxo  = sensorGetFluxo();
  float volume = sensorGetVolume();

  // Atualiza o display sempre
  displayAtualizar(fluxo, volume, wifiConectado());

  // Envia pro backend no intervalo configurado (padrao: 10s)
  unsigned long agora = millis();
  if (agora - ultimoEnvio >= INTERVALO_ENVIO_MS) {
    enviarDados(fluxo, volume);
    ultimoEnvio = agora;
  }

  delay(100); // pequena pausa pra nao sobrecarregar o processador
}
