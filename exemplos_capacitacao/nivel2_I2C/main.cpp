#include <Arduino.h>
#include <Wire.h>

// Pinos I2C padrao do ESP32
const int PINO_SDA = 21;
const int PINO_SCL = 22;

void setup() {
  Serial.begin(115200);
  // Inicializa o barramento I2C como mestre nos pinos definidos
  Wire.begin(PINO_SDA, PINO_SCL);
  delay(500);
  Serial.println("=== Nivel 2: Scanner de Barramento I2C ===");
}

void loop() {
  int dispositivosEncontrados = 0;
  Serial.println("\nVarrendo enderecos I2C (0x01 ate 0x7E)...");

  for (byte endereco = 1; endereco < 127; endereco++) {
    Wire.beginTransmission(endereco);
    byte erro = Wire.endTransmission();

    if (erro == 0) {
      Serial.print("Dispositivo encontrado no endereco: 0x");
      if (endereco < 16) {
        Serial.print("0");
      }
      Serial.println(endereco, HEX);
      dispositivosEncontrados++;
    } else if (erro == 4) {
      Serial.print("Erro desconhecido no endereco: 0x");
      Serial.println(endereco, HEX);
    }
  }

  if (dispositivosEncontrados == 0) {
    Serial.println("Nenhum dispositivo I2C encontrado. Verifique SDA, SCL, VCC e GND.");
  } else {
    Serial.print("Total encontrado: ");
    Serial.println(dispositivosEncontrados);
  }

  delay(5000); // Aguarda 5 segundos para a proxima varredura
}