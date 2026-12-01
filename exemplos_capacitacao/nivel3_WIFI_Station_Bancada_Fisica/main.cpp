#include <Arduino.h>
#include <WiFi.h>

// Substitua pelas credenciais da rede 2.4 GHz do laboratorio
const char* SSID = "SUA_REDE_WIFI";
const char* SENHA = "SUA_SENHA_WIFI";

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("=== Nivel 3: Conexao Wi-Fi (Modo STA) ===");

  // Define o ESP32 como cliente (Station)
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, SENHA);

  Serial.print("Conectando a rede ");
  Serial.println(SSID);

  // Aguarda ate que a conexao seja estabelecida
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado com sucesso!");
  Serial.print("Endereco IP atribuido: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Status: Online | IP: ");
    Serial.print(WiFi.localIP());
    Serial.print(" | Sinal (RSSI): ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
  } else {
    Serial.println("Conexao perdida. Tentando reconectar...");
    WiFi.reconnect();
  }
  delay(5000);
}