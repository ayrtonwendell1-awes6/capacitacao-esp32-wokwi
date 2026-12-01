# Capacitação ESP32 com PlatformIO e Wokwi (VS Code)

Repositório base para simulação de sistemas embarcados com ESP32 sem placa física.

## Pré-requisitos no VS Code
1. Instale a extensão **PlatformIO IDE** (ícone da formiga). *Atenção: não instale o `pioarduino` junto para evitar conflitos.*
2. Instale a extensão **Wokwi Simulator** e ative a licença gratuita (`F1` > `Wokwi: Request a New License`).

## Como executar
1. Clique em **Build** (ícone de visto na barra azul inferior). *Não clique em Upload, pois não há placa física.*
2. Pressione `F1` e execute **Wokwi: Start Simulator**.

## Como trocar de nível (Níveis 1 a 4)
- Copie o `main.cpp` da pasta `exemplos/` desejada e cole em `src/main.cpp`.
- Para alterar o circuito, clique com o botão direito em `diagram.json` > **Open With...** > **Text Editor**, e cole o JSON correspondente.
- Salve (`Ctrl + S`), clique em **Build** novamente e reinicie o simulador.