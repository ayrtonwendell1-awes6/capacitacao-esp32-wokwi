/*
                CAPACITACAO SISTEMAS EMBARCADOS
    Nível 01: UART
    README: Esse codigo faz a leitura nao bloqueante do teclado utilizando a uart0 esp32 e faz o envio entre 
    TX e RX na uart2 e faz a exibição no terminal.

*/

#include <Arduino.h>

// Pinos padrao da UART2 no ESP32 DevKit
const int RXD2 = 16;
const int TXD2 = 17;

String bufferUSB = "";
String bufferUART2 = "";

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);

  delay(500);
  Serial.println("=== Nivel 1: Teste de Comunicacao UART ===");
  Serial.println("Digite uma mensagem e pressione Enter:");
  Serial.print("> ");
}

void loop() {
  // 1. Leitura da USB caractere por caractere (so envia ao apertar Enter)
  while (Serial.available() > 0) {
    char c = Serial.read();

    // Detecta Enter (\r ou \n)
    if (c == '\r' || c == '\n') {
      if (bufferUSB.length() > 0) {
        Serial.println(); // Quebra a linha apos o texto digitado
        Serial.print("ESP32 recebeu via USB: ");
        Serial.println(bufferUSB);

        // Envia a mensagem completa pela UART2 (pino TX2 / GPIO 17)
        Serial2.println(bufferUSB);

        bufferUSB = ""; // Limpa o buffer para a proxima digitacao
        Serial.print("> ");
      }
    }
    // Suporte a tecla Backspace (ASCII 8 ou 127)
    else if (c == '\b' || c == 127) {
      if (bufferUSB.length() > 0) {
        bufferUSB.remove(bufferUSB.length() - 1);
        Serial.print("\b \b"); // Apaga o ultimo caractere visualmente no terminal
      }
    }
    // Aceita caracteres imprimiveis (letras, numeros, espaco, pontuacao)
    else if (c >= 32 && c <= 126) {
      bufferUSB += c;
      Serial.write(c); // Eco em tempo real: exibe a letra assim que voce digita
    }
  }

  // 2. Leitura nao bloqueante da UART2
  while (Serial2.available() > 0) {
    char c2 = Serial2.read();

    if (c2 == '\n') {
      bufferUART2.trim();
      if (bufferUART2.length() > 0) {
        Serial.print("\rRecebido na UART2: ");
        Serial.println(bufferUART2);
        Serial.print("> ");
      }
      bufferUART2 = "";
    } else {
      bufferUART2 += c2;
    }
  }
}