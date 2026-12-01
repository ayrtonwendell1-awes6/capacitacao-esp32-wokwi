#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// Credenciais padrao da rede Wi-Fi virtual do simulador Wokwi
const char* SSID = "Wokwi-GUEST";
const char* SENHA = "";
const int CANAL_WIFI = 6; // Especificar o canal 6 acelera a conexao no Wokwi

WebServer server(80);
int contadorAcessos = 0;

void paginaInicial() {
  contadorAcessos++;
  String html = "<!DOCTYPE html><html><head><meta charset='utf-8'>";
  html += "<title>ESP32 no Wokwi</title></head><body style='font-family:sans-serif; padding:20px;'>";
  html += "<h1>Servidor Web ESP32 Simulado no Wokwi</h1>";
  html += "<p><strong>Tempo ativo:</strong> " + String(millis() / 1000) + " segundos</p>";
  html += "<p><strong>Sinal Wi-Fi (RSSI):</strong> " + String(WiFi.RSSI()) + " dBm</p>";
  html += "<p><strong>Numero de acessos:</strong> " + String(contadorAcessos) + "</p>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("=== Teste 3: Wi-Fi + Servidor Web no Wokwi ===");

  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, SENHA, CANAL_WIFI);

  Serial.print("Conectando a Wokwi-GUEST");
  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    Serial.print(".");
  }

  Serial.println("\nConectado!");
  Serial.print("IP virtual do ESP32: ");
  Serial.println(WiFi.localIP());

  server.on("/", paginaInicial);
  server.begin();
  Serial.println("Servidor HTTP iniciado. Acesse http://localhost:8180 no navegador.");
}

void loop() {
  server.handleClient();
}