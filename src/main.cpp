#include <Arduino.h>
#include <IRremote.hpp>
#include <WiFi.h>
#include <ESPmDNS.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>

// ========================================
// CONFIGURACOES WI-FI E OTA
// ========================================

const char *ssid = "SENAI EDUCACIONAL";
const char *password = "info@134";
const char *hostnameOTA = "Controle-LG-ESP32"; // Nome que aparecera na IDE

// ========================================
// PINOS
// ========================================

const uint8_t pin_infraLed = 21;
const uint8_t pin_ledMute = 40;

const uint8_t Btn_Power = 2;
const uint8_t Btn_Aumentar = 42;
const uint8_t Btn_Diminuir = 41;
const uint8_t Btn_Mutar = 39;
const uint8_t Btn_Entradas = 38;

// ========================================
// CODIGOS LG NEC (CANDIDATOS)
// ========================================

const uint16_t LG_ADDRESS = 0x04;

const uint8_t CMD_POWER = 0x08;
const uint8_t CMD_VOL_UP = 0x02;
const uint8_t CMD_VOL_DOWN = 0x03;
const uint8_t CMD_MUTE = 0x09;
const uint8_t CMD_INPUT = 0x0B;

// ========================================
// DEBOUNCE
// ========================================

const unsigned long DEBOUNCE_MS = 50;

struct Botao
{
  uint8_t pino;
  bool estadoAtual;
  bool ultimaLeitura;
  unsigned long tempoDebounce;
};

Botao botaoPower = {Btn_Power, HIGH, HIGH, 0};
Botao botaoVolume = {Btn_Aumentar, HIGH, HIGH, 0};
Botao botaoVolumeDown = {Btn_Diminuir, HIGH, HIGH, 0};
Botao botaoMute = {Btn_Mutar, HIGH, HIGH, 0};
Botao botaoInput = {Btn_Entradas, HIGH, HIGH, 0};

// ========================================
// ESTADOS ESTIMADOS
// ========================================

bool tvLigada = false;
bool tvMutada = false;

// ========================================
// ENVIO INFRAVERMELHO
// ========================================

void enviarIR(uint8_t comando)
{
  IrSender.sendNEC(LG_ADDRESS, comando, 0);
  Serial.print("Comando IR enviado: 0x");
  Serial.println(comando, HEX);
}

// ========================================
// FUNCOES DOS BOTOES
// ========================================

void powerTV()
{
  enviarIR(CMD_POWER);
  tvLigada = !tvLigada;
  Serial.println("Power: ligar/desligar TV");
}

void volumeMais()
{
  enviarIR(CMD_VOL_UP);
  Serial.println("Volume aumentado");
}

void volumeMenos()
{
  enviarIR(CMD_VOL_DOWN);
  Serial.println("Volume diminuido");
}

void muteTV()
{
  enviarIR(CMD_MUTE);

  tvMutada = !tvMutada;

  digitalWrite(pin_ledMute, tvMutada ? HIGH : LOW);

  if (tvMutada)
  {
    Serial.println("TV mutada - LED aceso");
  }
  else
  {
    Serial.println("TV com som - LED apagado");
  }
}


void alternarEntrada()
{
  enviarIR(CMD_INPUT);
  Serial.println("Troca de entrada acionada");
}

// ========================================
// LEITURA DOS BOTOES COM DEBOUNCE
// ========================================

bool pressionado(Botao &botao)
{
  bool leitura = digitalRead(botao.pino);

  if (leitura != botao.ultimaLeitura)
  {
    botao.tempoDebounce = millis();
    botao.ultimaLeitura = leitura;
  }

  if ((millis() - botao.tempoDebounce) >= DEBOUNCE_MS)
  {
    if (leitura != botao.estadoAtual)
    {
      botao.estadoAtual = leitura;
      if (botao.estadoAtual == LOW)
      {
        return true;
      }
    }
  }

  return false;
}

void configurarOTA()
{
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Conectando ao Wi-Fi");
  unsigned long inicioTentativa = millis();

  // Tenta conectar por até 10 segundos (evita travar o controle caso o Wi-Fi caia)
  while (WiFi.status() != WL_CONNECTED && (millis() - inicioTentativa < 10000))
  {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED)
  {
    Serial.println("\nWi-Fi conectado!");
    Serial.print("Endereco IP: ");
    Serial.println(WiFi.localIP());

    ArduinoOTA.setHostname(hostnameOTA);
    // (Opcional) A linha abaixo configura uma senha para a atualização OTA. Se não quiser senha, comente ou remova esta linha.
    ArduinoOTA.setPassword("tv123");

    ArduinoOTA.onStart([]()
                       {
      String tipo = (ArduinoOTA.getCommand() == U_FLASH) ? "sketch" : "filesystem";
      Serial.println("Iniciando atualizacao OTA (" + tipo + ")"); });

    ArduinoOTA.onEnd([]()
                     { Serial.println("\nAtualizacao concluida! Reiniciando..."); });

    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total)
                          { Serial.printf("Progresso: %u%%\r", (progress / (total / 100))); });

    ArduinoOTA.onError([](ota_error_t error)
                       {
      Serial.printf("Erro [%u]: ", error);
      if (error == OTA_AUTH_ERROR) Serial.println("Falha na autenticacao");
      else if (error == OTA_BEGIN_ERROR) Serial.println("Falha ao iniciar");
      else if (error == OTA_CONNECT_ERROR) Serial.println("Falha na conexao");
      else if (error == OTA_RECEIVE_ERROR) Serial.println("Falha ao receber dados");
      else if (error == OTA_END_ERROR) Serial.println("Falha ao finalizar"); });

    ArduinoOTA.begin();
    Serial.println("OTA pronto para receber atualizacoes!");
  }
  else
  {
    Serial.println("\nFalha no Wi-Fi. O controle funcionara normalmente sem OTA.");
  }
}

void setup()
{
  Serial.begin(115200);

  pinMode(Btn_Power, INPUT_PULLUP);
  pinMode(Btn_Aumentar, INPUT_PULLUP);
  pinMode(Btn_Diminuir, INPUT_PULLUP);
  pinMode(Btn_Mutar, INPUT_PULLUP);
  pinMode(Btn_Entradas, INPUT_PULLUP);

  pinMode(pin_ledMute, OUTPUT);
  digitalWrite(pin_ledMute, LOW);

  IrSender.begin(pin_infraLed);

  configurarOTA();

  Serial.println("==============================");
  Serial.println("CONTROLE REMOTO LG ESP32-S3");
  Serial.println("==============================");
  Serial.println("Transmissor IR: GPIO 6");
  Serial.println("Power: GPIO 14");
  Serial.println("Volume +: GPIO 13");
  Serial.println("Volume -: GPIO 12");
  Serial.println("Mute: GPIO 11");
  Serial.println("Entradas: GPIO 10");
  Serial.println("Controle iniciado!");
}

void loop()
{
  ArduinoOTA.handle(); // Escuta pedidos de atualizacao sem bloquear os botoes

  if (pressionado(botaoPower))
  {
    powerTV();
  }

  if (pressionado(botaoVolume))
  {
    volumeMais();
  }

  if (pressionado(botaoVolumeDown))
  {
    volumeMenos();
  }

  if (pressionado(botaoMute))
  {
    muteTV();
  }

  if (pressionado(botaoInput))
  {
    alternarEntrada();
  }
}

//! Que Deus te abencoe :)
