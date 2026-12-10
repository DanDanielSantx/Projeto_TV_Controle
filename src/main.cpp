
#include <Arduino.h>
#include <IRremote.hpp>

// ========================================
// PINOS
// ========================================

const uint8_t pin_infraLed = 21;
const uint8_t pin_ledMute = 40;

const uint8_t Btn_Power = 35;
const uint8_t Btn_Aumentar = 42;
const uint8_t Btn_Diminuir = 41;
const uint8_t Btn_Mutar = 39;
const uint8_t Btn_Entradas = 38;

// ========================================
// CODIGOS LG NEC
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
// ESTADOS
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

  digitalWrite(pin_ledMute, tvMutada ? HIGH : LOW);

  Serial.println(
    tvMutada ? "TV mutada - LED aceso"
             : "TV com som - LED apagado"
  );
}

void alternarEntrada() {
  enviarIR(CMD_INPUT);
  Serial.println("Troca de entrada acionada");
}

// ========================================
// LEITURA DOS BOTOES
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

  pinMode(pin_ledMute, OUTPUT);
  digitalWrite(pin_ledMute, LOW);

  IrSender.begin(pin_infraLed);

  Serial.println("==============================");
  Serial.println("CONTROLE REMOTO LG ESP32-S3");
  Serial.println("==============================");

  Serial.println("IR: GPIO 21");
  Serial.println("Power: GPIO 35");
  Serial.println("Volume +: GPIO 42");
  Serial.println("Volume -: GPIO 41");
  Serial.println("Mute: GPIO 39");
  Serial.println("Entradas: GPIO 38");
  Serial.println("LED Mute: GPIO 40");

  Serial.println("Wi-Fi e OTA desativados para teste.");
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
