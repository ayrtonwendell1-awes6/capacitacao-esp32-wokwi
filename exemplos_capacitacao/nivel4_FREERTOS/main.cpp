#include <Arduino.h>

const int PINO_LED = 2; // LED interno da maioria das placas ESP32 DevKit

// Tarefa 1: Controla o piscar do LED de forma independente
void tarefaPiscarLED(void* parametro) {
  pinMode(PINO_LED, OUTPUT);
  for (;;) { // Loop infinito obrigatorio em tarefas do FreeRTOS
    digitalWrite(PINO_LED, HIGH);
    vTaskDelay(pdMS_TO_TICKS(500)); // Libera a CPU por 500 ms
    digitalWrite(PINO_LED, LOW);
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

// Tarefa 2: Envia relatorio periodico pela porta Serial
void tarefaTelemetria(void* parametro) {
  int contador = 0;
  for (;;) {
    contador++;
    Serial.print("[Telemetria #");
    Serial.print(contador);
    Serial.print("] Executando no Nucleo: ");
    Serial.print(xPortGetCoreID());
    Serial.print(" | Tempo ativo: ");
    Serial.print(millis() / 1000);
    Serial.println(" s");
    vTaskDelay(pdMS_TO_TICKS(2000)); // Executa a cada 2 segundos
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("=== Nivel 4: Multitarefa com FreeRTOS ===");

  // Cria a Tarefa 1 fixada no Nucleo 0
  xTaskCreatePinnedToCore(
    tarefaPiscarLED,  // Funcao da tarefa
    "TaskLED",        // Nome descritivo
    2048,             // Tamanho da pilha (Stack) em bytes
    NULL,             // Parametro de entrada
    1,                // Prioridade (maior numero = maior prioridade)
    NULL,             // Handle da tarefa (opcional)
    0                 // Nucleo (Core 0)
  );

  // Cria a Tarefa 2 fixada no Nucleo 1
  xTaskCreatePinnedToCore(
    tarefaTelemetria, // Funcao da tarefa
    "TaskTelemetria", // Nome descritivo
    4096,             // Pilha maior (4096 bytes) por usar Serial
    NULL,             // Parametro de entrada
    1,                // Prioridade
    NULL,             // Handle da tarefa (opcional)
    1                 // Nucleo (Core 1)
  );
}

void loop() {
  // O loop principal pode ficar vazio, pois o FreeRTOS gerencia as tarefas
  vTaskDelay(pdMS_TO_TICKS(1000));
}