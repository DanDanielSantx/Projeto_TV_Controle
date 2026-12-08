
#include <Arduino.h> 
#include <IRremote.hpp>

// ========================================
// PINOS
// ========================================

const uint8_t IR_SEND_PIN = 21;

const uint8_t BTN_POWER = 42;
const uint8_t BTN_VOL_UP = 41;
const uint8_t BTN_MUTE = 40;
const uint8_t BTN_INPUT = 39;

// ========================================
// CODIGOS LG NEC (CANDIDATOS)
// ========================================

const uint16_t LG_ADDRESS = 0x04;

const uint8_t CMD_POWER = 0x08;
const uint8_t CMD_VOL_UP = 0x02;
const uint8_t CMD_MUTE = 0x09;
const uint8_t CMD_INPUT = 0x0B;

// ========================================
// CONFIGURACAO DE DEBOUNCE
// ========================================

const unsigned long DEBOUNCE_MS = 50;

struct Botao {
  uint8_t pino;
  bool estadoAtual;
  bool ultimaLeitura;
  unsigned long tempoDebounce;
};

Botao botaoPower = {BTN_POWER, HIGH, HIGH, 0};
Botao botaoVolume = {BTN_VOL_UP, HIGH, HIGH, 0};
Botao botaoMute = {BTN_MUTE, HIGH, HIGH, 0};
Botao botaoInput = {BTN_INPUT, HIGH, HIGH, 0};

// ========================================
// ESTADOS ESTIMADOS DA TV
// ========================================

bool tvLigada = false;
bool tvMutada = false;

// ========================================
// ENVIO INFRAVERMELHO
// ========================================

void enviarIR(uint8_t comando) {
  IrSender.sendNEC(LG_ADDRESS, comando, 0);

  Serial.println("Comando IR enviado!");
}

// ========================================
// FUNCOES DA TV
// ========================================

void powerTV() {
  enviarIR(CMD_POWER);

  tvLigada = !tvLigada;

  Serial.println("Power acionado");
}

void volumeMais() {
  enviarIR(CMD_VOL_UP);

  Serial.println("Volume aumentado");
}

void muteTV() {
  enviarIR(CMD_MUTE);

  tvMutada = !tvMutada;

  Serial.println("Mute acionado");
}

void alternarEntrada() {
  enviarIR(CMD_INPUT);

  Serial.println("Entrada acionada");
}

// ========================================
// LEITURA DO BOTAO COM DEBOUNCE
// Retorna true uma unica vez por pressionamento
// ========================================

bool pressionado(Botao &botao) {

  bool leitura = digitalRead(botao.pino);

  if (leitura != botao.ultimaLeitura) {
    botao.tempoDebounce = millis();
    botao.ultimaLeitura = leitura;
  }

  if ((millis() - botao.tempoDebounce) >= DEBOUNCE_MS) {

    if (leitura != botao.estadoAtual) {
      botao.estadoAtual = leitura;

      if (botao.estadoAtual == LOW) {
        return true;
      }
    }
  }

  return false;
}

// ========================================
// SETUP
// ========================================

void setup() {

  Serial.begin(115200);

  pinMode(BTN_POWER, INPUT_PULLUP);
  pinMode(BTN_VOL_UP, INPUT_PULLUP);
  pinMode(BTN_MUTE, INPUT_PULLUP);
  pinMode(BTN_INPUT, INPUT_PULLUP);

  IrSender.begin(IR_SEND_PIN);

  Serial.println("Controle IR LG iniciado!");
  Serial.println("LED IR: GPIO 21");
  Serial.println("Power: GPIO 42");
  Serial.println("Volume +: GPIO 41");
  Serial.println("Mute: GPIO 40");
  Serial.println("Input: GPIO 39");
}

// ========================================
// LOOP
// ========================================

void loop() {

  if (pressionado(botaoPower)) {
    powerTV();
  }

  if (pressionado(botaoVolume)) {
    volumeMais();
  }

  if (pressionado(botaoMute)) {
    muteTV();
  }

  if (pressionado(botaoInput)) {
    alternarEntrada();
  }
}


//! Que Deus te abencoe :)
