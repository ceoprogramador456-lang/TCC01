#ifndef CONFIG_H
#define CONFIG_H

// ─── WiFi ───────────────────────────────────────────
#define WIFI_SSID     "NOME_DA_SUA_REDE"
#define WIFI_PASSWORD "SENHA_DA_SUA_REDE"

// ─── Backend ────────────────────────────────────────
// Quando seu colega tiver o servidor rodando, ele te passa o IP
// Exemplo: "http://192.168.1.10:3000/api/leituras"
#define API_URL "http://IP_DO_COLEGA:3000/api/leituras"

// ─── Sensor YF-S201 ─────────────────────────────────
#define SENSOR_PIN        18     // pino GPIO onde o sensor esta conectado
#define PULSOS_POR_LITRO  450    // calibracao do YF-S201 (450 pulsos = 1 litro)

// ─── Display OLED SSD1306 ───────────────────────────
#define OLED_WIDTH  128
#define OLED_HEIGHT 64
#define OLED_ADDR   0x3C         // endereco I2C padrao do SSD1306

// ─── Intervalo de envio ─────────────────────────────
#define INTERVALO_ENVIO_MS 10000 // envia dados a cada 10 segundos

// ─── Identificacao do dispositivo ───────────────────
#define DEVICE_ID "sensor_01"

#endif
