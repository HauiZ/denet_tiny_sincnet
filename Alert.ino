#include <WiFi.h>
#include "driver/i2s.h"

// ===== WIFI =====
const char* ssid = "DukKhese";
const char* pass = "cancubuthongminh";

// ===== TCP =====
WiFiServer server(5000);
WiFiClient client;

// ===== I2S =====
#define I2S_WS   25
#define I2S_SD   33
#define I2S_SCK  26

int16_t audioBuffer[256];

void setup() {
  Serial.begin(115200);
  delay(1000);

  // ===== WIFI CONNECT =====
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());   // 🔥 IP HIỂN THỊ Ở ĐÂY

  // ===== TCP SERVER =====
  server.begin();
  Serial.println("TCP server started (port 5000)");

  // ===== I2S CONFIG =====
  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = 16000,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_I2S,
    .dma_buf_count = 4,
    .dma_buf_len = 256
  };

  i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_SCK,
    .ws_io_num = I2S_WS,
    .data_out_num = -1,
    .data_in_num = I2S_SD
  };

  i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pin_config);
  i2s_zero_dma_buffer(I2S_NUM_0);

  Serial.println("INMP441 ready");
}

void loop() {
  if (!client) {
    client = server.available();
    if (client) Serial.println("Python client connected!");
    return;
  }

  int32_t raw[256];
  size_t bytesRead;
  i2s_read(I2S_NUM_0, raw, sizeof(raw), &bytesRead, portMAX_DELAY);

  for (int i = 0; i < 256; i++) {
    audioBuffer[i] = raw[i] >> 14;
  }

  client.write((uint8_t*)audioBuffer, sizeof(audioBuffer));
}
