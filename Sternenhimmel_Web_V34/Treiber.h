#pragma once
#include <Wire.h>
constexpr uint8_t PCA_ADDR = 0x40;
constexpr uint8_t REG_MODE1 = 0x00, REG_MODE2 = 0x01, REG_PWM = 0x06, REG_DIV = 0xfe;
bool busOK = false;
const char *stateText = "Start";

bool sendReg(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(PCA_ADDR);
  Wire.write(reg);
  Wire.write(val);
  return Wire.endTransmission() == 0;
}

bool readBlock(uint8_t reg, uint8_t *dest, size_t count) {
  Wire.beginTransmission(PCA_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(PCA_ADDR, count) != count) return false;
  for (size_t i = 0; i < count; ++i) dest[i] = Wire.read();
  return true;
}

bool expectReg(uint8_t reg, uint8_t val) {
  uint8_t actual = 0;
  return readBlock(reg, &actual, 1) && actual == val;
}

bool setPWM(uint8_t ch, uint16_t duty) {
  if (ch > 15 || duty > 4095) return false;
  uint8_t reg = REG_PWM + 4 * ch;
  uint8_t data[4] = {0, 0, uint8_t(duty & 255), uint8_t(duty == 0 ? 16 : duty >> 8)};
  Wire.beginTransmission(PCA_ADDR);
  Wire.write(reg);
  Wire.write(data, sizeof data);
  if (Wire.endTransmission() != 0) return false;
  uint8_t back[4];
  return readBlock(reg, back, 4) && memcmp(data, back, 4) == 0;
}

bool allOff() {
  bool ok = true;
  for (uint8_t i = 0; i < 16; ++i) {
    if (!setPWM(i, 0)) ok = false;
  }
  return ok;
}

bool preparePCA() {
  if (!busOK) {
    stateText = "FEHLER: I2C-Start GPIO6/7";
    return false;
  }
  // Nur beim Initialisieren (Start oder expliziter Neustart) auf ACK warten.
  // Laufende Schreib- und Lesefehler stoppen die Ausgabe weiterhin sofort.
  bool antwort = false;
  for (uint8_t versuch = 0; versuch < 6; ++versuch) {
    if (versuch) delay(100);
    Wire.beginTransmission(PCA_ADDR);
    if (Wire.endTransmission() == 0) {
      antwort = true;
      if (versuch) Serial.printf("PCA9685 bereit nach %u Versuchen\n", unsigned(versuch+1));
      break;
    }
  }
  if (!antwort) {
    stateText = "FEHLER: kein ACK an 0x40. VCC, Masse, SDA und SCL pruefen.";
    return false;
  }
  stateText = "FEHLER: PCA9685 Registerpruefung";
  // SLEEP + Auto-Inkrement, invertierter Open-Drain-Ausgang fuer LED-Kathode.
  if (!sendReg(REG_MODE1, 0x30) || !sendReg(REG_MODE2, 0x12) ||
      !sendReg(REG_DIV, 14) || !expectReg(REG_MODE2, 0x12) ||
      !expectReg(REG_DIV, 14) || !allOff() || !sendReg(REG_MODE1, 0x20)) return false;
  delay(2);
  if (!sendReg(REG_MODE1, 0xa0)) return false;
  delay(2);
  uint8_t mode = 0;
  if (!readBlock(REG_MODE1, &mode, 1) || (mode & 0x7f) != 0x20) return false;
  stateText = "PCA9685 OK";
  return true;
}
