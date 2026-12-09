#include <Arduino.h>
#include <IRremote.hpp>

// ========================================
// PINOS
// ========================================

const uint8_t pin_infraLed = 6;

const uint8_t Btn_Power = 14;
const uint8_t Btn_Aumentar = 13;
const uint8_t Btn_Diminuir = 12;
const uint8_t Btn_Mutar = 11;
const uint8_t Btn_Entradas = 10;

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

struct Botao {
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

void enviarIR(uint8_t comando) {

  IrSender.sendNEC(LG_ADDRESS, comando, 0);

  Serial.print("Comando IR enviado: 0x");
  Serial.println(comando, HEX);
}

// ========================================
// FUNCOES DOS BOTOES
// ========================================

void powerTV() {

  enviarIR(CMD_POWER);

  tvLigada = !tvLigada;

  Serial.println("Power: ligar/desligar TV");
}

void volumeMais() {

  enviarIR(CMD_VOL_UP);

  Serial.println("Volume aumentado");
}

void volumeMenos() {

  enviarIR(CMD_VOL_DOWN);

  Serial.println("Volume diminuido");
}

void muteTV() {

  enviarIR(CMD_MUTE);

  tvMutada = !tvMutada;

  Serial.println("Mute acionado");
}

void alternarEntrada() {

  enviarIR(CMD_INPUT);

  Serial.println("Troca de entrada acionada");
}

// ========================================
// LEITURA DOS BOTOES COM DEBOUNCE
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

  pinMode(Btn_Power, INPUT_PULLUP);
  pinMode(Btn_Aumentar, INPUT_PULLUP);
  pinMode(Btn_Diminuir, INPUT_PULLUP);
  pinMode(Btn_Mutar, INPUT_PULLUP);
  pinMode(Btn_Entradas, INPUT_PULLUP);

  IrSender.begin(pin_infraLed);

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

  if (pressionado(botaoVolumeDown)) {
    volumeMenos();
  }

  if (pressionado(botaoMute)) {
    muteTV();
  }

  if (pressionado(botaoInput)) {
    alternarEntrada();
  }
}

//! Que Deus te abencoe :)

