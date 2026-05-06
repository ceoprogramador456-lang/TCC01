#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>
#include "config.h"

// ─── Variaveis do sensor ─────────────────────────────
volatile unsigned long contadorPulsos = 0;  // conta pulsos do sensor
float fluxoLPM        = 0.0;               // litros por minuto atual
float volumeTotalL    = 0.0;               // volume acumulado em litros
unsigned long ultimaLeitura = 0;           // controle de tempo

// ─── Interrupcao: chamada a cada pulso do sensor ─────
void IRAM_ATTR contarPulso() {
  contadorPulsos++;
}

// ─── Inicializa o sensor ─────────────────────────────
void sensorSetup() {
  pinMode(SENSOR_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(SENSOR_PIN), contarPulso, FALLING);
  Serial.println("[SENSOR] YF-S201 iniciado no pino " + String(SENSOR_PIN));
}

// ─── Calcula fluxo e volume ──────────────────────────
// Chame essa funcao no loop() a cada 1 segundo
void sensorAtualizar() {
  unsigned long agora = millis();
  unsigned long deltaMS = agora - ultimaLeitura;

  if (deltaMS >= 1000) {
    // Desabilita interrupcao pra ler o contador com seguranca
    detachInterrupt(digitalPinToInterrupt(SENSOR_PIN));
    unsigned long pulsos = contadorPulsos;
    contadorPulsos = 0;
    attachInterrupt(digitalPinToInterrupt(SENSOR_PIN), contarPulso, FALLING);

    // Calcula litros por minuto
    // Formula: (pulsos por segundo / pulsos por litro) * 60
    float pulsosPorSegundo = pulsos / (deltaMS / 1000.0);
    fluxoLPM = (pulsosPorSegundo / PULSOS_POR_LITRO) * 60.0;

    // Acumula volume total
    volumeTotalL += (pulsosPorSegundo / PULSOS_POR_LITRO) * (deltaMS / 1000.0);

    ultimaLeitura = agora;

    Serial.printf("[SENSOR] Fluxo: %.2f L/min | Volume total: %.3f L\n",
                  fluxoLPM, volumeTotalL);
  }
}

// ─── Retorna fluxo atual ─────────────────────────────
float sensorGetFluxo() {
  return fluxoLPM;
}

// ─── Retorna volume acumulado ────────────────────────
float sensorGetVolume() {
  return volumeTotalL;
}

#endif
