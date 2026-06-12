# Firmware IoT - Coleta de Borda (ESP32 + DHT22)

Este módulo constitui o componente de hardware (borda) do ecossistema de monitoramento climático. Ele é responsável por realizar leituras intermitentes de temperatura e umidade relativa do ar utilizando um sensor DHT22, processar os dados localmente no microcontrolador ESP32 e transmitir os payloads estruturados em formato JSON via protocolo de aplicação MQTT.

## Arquitetura do Ecossistema (Integração Full-Stack)

Este projeto de hardware não opera de forma isolada; ele é a fundação de coleta de dados para uma plataforma completa de monitoramento e prevenção de mofo. O fluxo completo da informação segue a arquitetura abaixo:

1. **Borda (Este Repositório):** O ESP32 lê o sensor DHT22 a cada 60 segundos e publica o payload JSON no Broker MQTT público do laboratório (`cefet-nf/iot/thais_willian/sensor-umidade/dados`).
2. **Backend (API Node.js/Express):** Um serviço em segundo plano roda um cliente MQTT que escuta permanentemente o mesmo tópico. Ao receber o pacote, a API valida as informações e as persiste em um banco de dados relacional **MySQL**.
3. **Frontend (Dashboard Web com Vite + Chart.js):** Uma aplicação web consome os endpoints da API Express para renderizar gráficos interativos e painéis analíticos em tempo real (filtros Ao Vivo, 24 Horas e 7 Dias), disparando alertas visuais baseados nos índices de umidade coletados por este dispositivo.

🔗 **Repositório da Aplicação Web:** Todo o código do servidor Express, das queries de banco de dados e da interface gráfica com o painel de monitoramento dinâmico pode ser encontrado em:  
👉 [https://github.com/thaismunier/mold-prevention](https://github.com/thaismunier/mold-prevention)

---

## Tecnologias e Ferramentas Utilizadas

- **Linguagem:** C++ (Framework Arduino)
- **IDE/Ambiente:** VS Code + PlatformIO Core
- **Hardware Base:** Módulo ESP32 DevKit v1
- **Sensor:** DHT22 (AM2302) de alta precisão

---

## Estrutura de Pastas Interna

```text
├── .pio/                  # Arquivos de compilação locais do PlatformIO
├── include/               # Headers e definições globais do projeto (.h)
├── lib/                   # Bibliotecas customizadas locais de terceiros
├── src/
│   └── main.cpp           # Arquivo lógico central de execução (C++)
├── platformio.ini         # Arquivo central de gerenciamento e build do firmware
└── private_settings.ini   # Arquivo local de credenciais sensíveis (ignorado no Git)
```

## Configuração e Isolamento de Credenciais

O projeto foi arquitetado de forma a desacoplar dados sensíveis de infraestrutura física (chaves de rede e senhas) do código-fonte utilizando o gerenciador de build do PlatformIO.

### 1. Criar Arquivo de Segredos

Crie um arquivo chamado private_settings.ini na raiz deste diretório contendo a estrutura a seguir preenchida com as credenciais da infraestrutura alvo:

```ini
[secrets]
wifi_ssid = NOME_DA_SUA_REDE
wifi_pass = SENHA_DO_WIFI

mqtt_server = ENDERECO_DO_BROKER
mqtt_port = 1883
mqtt_user = USUARIO_MQTT
mqtt_pass = SENHA_MQTT
mqtt_topic = cefet-nf/iot/thais_willian/sensor-umidade/dados
```

| Segurança: O arquivo `private_settings.ini` está explicitado no `.gitignore` e não deve ser enviado para os repositórios públicos.

## Compilação e Gravação no Dispositivo

Como o projeto utiliza a infraestrutura unificada do PlatformIO, o gerenciamento de dependências e a instalação de drivers é automatizado no primeiro build.

1. Abra a pasta do projeto no VS Code com a extensão do PlatformIO ativa.
2. Conecte o ESP32 ao computador via cabo Micro-USB / USB-C de transmissão de dados.
3. Para compilar o firmware e baixar as bibliotecas, clique no ícone do PlatformIO (formato de formiga) e execute:

```bash
Build
```

4. Com a compilação concluída com sucesso, efetue a gravação na memória Flash do dispositivo:

```bash
Upload
```

5. Abra o terminal serial integrado para acompanhar o log em tempo real das conexões e das transmissões de payloads:

```bash
Monitor (Baud Rate: 115200)
```

## Formato do Payload Transmitido

As mensagens de telemetria climática são publicadas a cada 60 segundos (1 minuto) no broker configurado utilizando a seguinte assinatura de dados JSON pura:

```json
{
    "umidade": 68.4,
    "temperatura": 19.5
}
```
