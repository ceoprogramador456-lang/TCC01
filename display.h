#ifndef DISPLAY_H
#define DISPLAY_H

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"

Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);

// ─── Inicializa o display ────────────────────────────
void displaySetup() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("[DISPLAY] ERRO: display nao encontrado!");
    return;
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Tela de boas vindas
  display.setTextSize(1);
  display.setCursor(10, 20);
  display.println("Monitor de Agua");
  display.setCursor(20, 38);
  display.println("Iniciando...");
  display.display();
  delay(2000);

  Serial.println("[DISPLAY] OLED SSD1306 iniciado");
}

// ─── Atualiza os dados na tela ───────────────────────
// Parte amarela (linhas 0-15px): titulo
// Parte azul    (linhas 16+px) : valores
void displayAtualizar(float fluxo, float volume, bool wifiConectado) {
  display.clearDisplay();

  // ── Linha amarela: titulo ──
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("  Monitor de Agua");

  // Separador
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  // ── Area azul: valores ──
  display.setTextSize(1);
  display.setCursor(0, 16);
  display.print("Fluxo:");

  display.setTextSize(2);
  display.setCursor(0, 26);
  display.printf("%.1f", fluxo);
  display.setTextSize(1);
  display.print(" L/min");

  display.setTextSize(1);
  display.setCursor(0, 48);
  display.printf("Total: %.2f L", volume);

  // Icone de WiFi no canto inferior direito
  display.setCursor(100, 56);
  display.print(wifiConectado ? "WiFi" : "----");

  display.display();
}

// ─── Mostra mensagem de erro ─────────────────────────
void displayErro(String mensagem) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("!! ERRO !!");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.setCursor(0, 18);
  display.println(mensagem);
  display.display();
}

// ─── Mostra status do WiFi ───────────────────────────
void displayWifi(String status) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Conectando WiFi...");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.setCursor(0, 20);
  display.println(status);
  display.display();
}

#endif
