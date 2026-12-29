#pragma once
// SternenhimmelModi 1.0.0 | Freigegeben am 26.12.2026
#include <Arduino.h>
#include <esp_system.h>
#include <math.h>

namespace Sternlicht {
enum class Modus : uint8_t { Natuerlich=1, Atmen, Funkeln, Doppel, Nachgluehen, Meteor, Referenz };
constexpr uint16_t PULSE_MIN = 16, PULSE_MAX = 410, LOWEST_PEAK = 184;
constexpr uint32_t FRAME_MS = 10;
static_assert(PULSE_MIN < LOWEST_PEAK && LOWEST_PEAK <= PULSE_MAX && PULSE_MAX <= 410, "PWM");

// Eine eigene Konfiguration je LED. Null ms belaesst bei Natuerlich die
// jeweilige Zufallszeit. Mit Prozentwerten bleibt der Zufall beim Strecken
// erhalten. Alternativ ueberschreibt eine feste Zeit in ms die ganze Flanke.
// Webserver spaeter: Schreibwuensche im loop() mit setzeZeiten uebernehmen.
struct PulsZeiten {
  uint32_t anstiegMs, abstiegMs;
  uint16_t anstiegProzent, abstiegProzent;

  static constexpr uint32_t zeit(uint32_t basis, uint32_t fest, uint16_t prozent) {
    return fest ? fest : ((basis * prozent + 500) / 1000) * 10;
  }
  static constexpr bool gueltig(uint32_t ms, uint16_t prozent, bool mitZufall) {
    return (ms == 0 && mitZufall && prozent >= 10 && prozent <= 1000) ||
           (ms >= 100 && ms <= 600000 && prozent == 100);
  }
};

static_assert(PulsZeiten::zeit(2730, 0, 100) == 2730, "Originalzeit");
static_assert(PulsZeiten::zeit(4000, 0, 150) == 6000, "Zeit strecken");
static_assert(PulsZeiten::zeit(3000, 7000, 100) == 7000, "Feste Zeit");
static_assert(!PulsZeiten::gueltig(0, 100, false), "Kein Nullintervall");

// Zeitmarken relativ zum 8-s-Muster der Vorschau. Die vier Lichtakzente
// steigen weich an und klingen langsamer ab. Keine Zufallswerte pro Frame.
struct LichtAkzent {
  uint16_t start, hoch, runter, plusPWM;
};
constexpr uint16_t FUNKEL_GRENZE = 327;
constexpr uint32_t MUSTER_MS = 8000;
constexpr size_t AKZENTE = 4;
static_assert(FUNKEL_GRENZE <= PULSE_MAX, "Funkelgrenze");

struct PulsKonfiguration {
  // Jeweils Anstieg ms, Abstieg ms, Anstieg %, Abstieg %.
  PulsZeiten natuerlich = {0, 0, 100, 100};
  PulsZeiten atmen = {6000, 6000, 100, 100};
  PulsZeiten funkeln = {4000, 4000, 100, 100};
  PulsZeiten erster = {1118, 1482, 100, 100};
  PulsZeiten zweiter = {1232, 1568, 100, 100};
  uint32_t pauseMs = 2600;
  PulsZeiten nachgluehen = {1500, 6500, 100, 100};
  LichtAkzent muster[AKZENTE] = {
    {1100, 306, 544, 120}, {2500, 378, 672, 214},
    {4400, 266, 474, 132}, {5300, 346, 614, 154}
  };
  static constexpr uint32_t minDauer = 4000, maxDauer = 9000;
  static constexpr uint16_t minAnteil = 38, maxAnteil = 60;
  static_assert(1000 <= minDauer && minDauer <= maxDauer && maxDauer <= 60000, "Dauer");
  static_assert(10 <= minAnteil && minAnteil <= maxAnteil && maxAnteil <= 90, "Anteil");

  bool setzeZeiten(Modus modus, const PulsZeiten &neu, bool zweiteFlanke = false) {
    if (modus != Modus::Natuerlich && modus != Modus::Atmen && modus != Modus::Funkeln &&
        modus != Modus::Doppel && modus != Modus::Nachgluehen) return false;
    if (modus == Modus::Funkeln && (neu.anstiegMs < 1000 || neu.abstiegMs < 1000)) return false;
    bool zufall = modus == Modus::Natuerlich;
    if (!PulsZeiten::gueltig(neu.anstiegMs, neu.anstiegProzent, zufall) ||
        !PulsZeiten::gueltig(neu.abstiegMs, neu.abstiegProzent, zufall)) return false;
    if (zufall) natuerlich = neu;
    else if (modus == Modus::Funkeln) funkeln = neu;
    else if (modus == Modus::Doppel) {
      if (zweiteFlanke) zweiter = neu; else erster = neu;
    }
    else if (modus == Modus::Nachgluehen) nachgluehen = neu;
    else atmen = neu;
    return true;
  }
};

// Momentaufnahme eines ganzen Pulses. Aenderungen in der Konfiguration
// veraendern keinen laufenden Puls. Beide Flanken enden mit Steigung null.
struct PulsProfil {
  uint32_t dauer, anstieg;
  uint16_t spitze;
  const char *name;
  bool funkelt, doppelt;
  uint32_t dauer1, dauer2, anstieg2;
  LichtAkzent akzent[AKZENTE];
  void planen(Modus modus, const PulsKonfiguration &cfg) {
    funkelt = modus == Modus::Funkeln;
    doppelt = modus == Modus::Doppel;
    if (doppelt) {
      name = "Doppelpuls";
      anstieg = cfg.erster.anstiegMs;
      dauer1 = anstieg + cfg.erster.abstiegMs;
      anstieg2 = cfg.zweiter.anstiegMs;
      dauer2 = anstieg2 + cfg.zweiter.abstiegMs;
      dauer = dauer1 + dauer2 + cfg.pauseMs;
      spitze = 350;
      return;
    }
    if (modus == Modus::Nachgluehen) {
      name = "Nachgluehen";
      anstieg = cfg.nachgluehen.anstiegMs;
      dauer = anstieg + cfg.nachgluehen.abstiegMs;
      spitze = 369;
      return;
    }
    if (funkelt) {
      name = "Funkeln";
      anstieg = cfg.funkeln.anstiegMs;
      dauer = anstieg + cfg.funkeln.abstiegMs;
      spitze = 105; // Grundpuls, etwa 2,6 % PWM am Scheitel.
      for (size_t i = 0; i < AKZENTE; ++i) {
        LichtAkzent a = cfg.muster[i];
        // +/- 60 ms Versatz und 88..103 % Akzentstaerke.
        a.start = uint16_t(a.start - 60 + (esp_random() % 13) * 10);
        a.plusPWM = uint16_t((a.plusPWM * (88 + esp_random() % 16) + 50) / 100);
        akzent[i] = a;
      }
      return;
    }
    if (modus == Modus::Referenz || modus == Modus::Meteor) {
      name = modus == Modus::Meteor ? "Sternschnuppe" : "Referenz";
      dauer = 6300;
      anstieg = 3150;
      spitze = PULSE_MAX;
      return;
    }
    if (modus == Modus::Atmen) {
      name = "Langsames Atmen";
      anstieg = cfg.atmen.anstiegMs;
      dauer = anstieg + cfg.atmen.abstiegMs;
      spitze = 246;
      return;
    }
    name = "Natuerlich";
    const uint32_t basis = cfg.minDauer + FRAME_MS *
        (esp_random() % ((cfg.maxDauer - cfg.minDauer)/FRAME_MS + 1));
    const uint32_t anteil = cfg.minAnteil + esp_random() % (cfg.maxAnteil - cfg.minAnteil + 1);
    const uint32_t oben = ((basis * anteil + 500) / 1000) * 10;
    const PulsZeiten &z = cfg.natuerlich;
    anstieg = PulsZeiten::zeit(oben, z.anstiegMs, z.anstiegProzent);
    dauer = anstieg + PulsZeiten::zeit(basis - oben, z.abstiegMs, z.abstiegProzent);
    spitze = LOWEST_PEAK + esp_random() % (PULSE_MAX - LOWEST_PEAK + 1);
  }
  static uint16_t kurve(uint32_t t, uint32_t hoch, uint32_t laenge, uint16_t ziel) {
    if (t == 0 || t >= laenge) return PULSE_MIN;
    if (t == hoch) return ziel;
    float x = t < hoch ? t / float(hoch) : (laenge-t) / float(laenge-hoch);
    float wave = 0.5f - 0.5f * cosf(3.141592654f * x);
    float level = sqrtf(PULSE_MIN) + (sqrtf(ziel) - sqrtf(PULSE_MIN)) * wave;
    return uint16_t(lroundf(level*level));
  }
  uint16_t wert(uint32_t t, int &index) const {
    index = -1;
    if (doppelt) {
      if (t < dauer1) { index = 0; return kurve(t,anstieg,dauer1,spitze); }
      if (t < dauer1+dauer2) { index = 1; return kurve(t-dauer1,anstieg2,dauer2,170); }
      return PULSE_MIN;
    }
    const uint16_t grund = kurve(t,anstieg,dauer,spitze);
    if (!funkelt || t >= dauer) return grund;
    // Das ganze Muster skaliert mit der Zykluszeit.
    uint32_t zeit = uint32_t(uint64_t(t) * MUSTER_MS / dauer);
    for (size_t i = 0; i < AKZENTE; ++i) {
      const LichtAkzent &a = akzent[i];
      if (zeit < a.start) continue;
      uint32_t lokal = zeit - a.start;
      uint32_t laenge = a.hoch + a.runter;
      if (lokal >= laenge) continue;
      index = int(i);
      uint16_t summe = grund + kurve(lokal,a.hoch,laenge,PULSE_MIN+a.plusPWM) - PULSE_MIN;
      return summe > FUNKEL_GRENZE ? FUNKEL_GRENZE : summe;
    }
    return grund;
  }
};

// Unveraenderte Effektklasse der freigegebenen Version 2.
class SternschnuppeV2 {
 public:
  static constexpr uint16_t minimum = 16;
  static constexpr uint16_t maximum = 4095;
  bool aktiv() const { return phase != Inaktiv; }

  bool starten(uint32_t jetzt, uint16_t istPWM, uint16_t anstiegMs, uint16_t schweifMs) {
    if (aktiv() || istPWM != minimum || anstiegMs < 100 || anstiegMs > 160 ||
        schweifMs < 950 || schweifMs > 1450) return false;
    anstieg = anstiegMs;
    schweif = schweifMs;
    wechsel(Tief, jetzt);
    return true;
  }

  uint16_t pwm(uint32_t jetzt) {
    const uint32_t t = jetzt - beginn;
    switch (phase) {
      case Tief:
        if (t >= 180) wechsel(Anstieg, jetzt);
        return minimum;
      case Anstieg:
        if (t < anstieg) {
          float x = t / float(anstieg);
          return wert(x*x*(3-2*x));
        }
        wechsel(Spitze, jetzt);
        return maximum;
      case Spitze:
        if (t >= 70) wechsel(Schweif, jetzt);
        return maximum;
      case Schweif:
        if (t < schweif) {
          float x = 1.0f - t / float(schweif);
          return wert(x*x*x);
        }
        wechsel(Ruhe, jetzt);
        return minimum;
      case Ruhe:
        if (t >= 180) wechsel(Inaktiv, jetzt);
        return minimum;
      default: return minimum;
    }
  }

 private:
  enum Zustand : uint8_t { Inaktiv, Tief, Anstieg, Spitze, Schweif, Ruhe };
  Zustand phase = Inaktiv;
  uint32_t beginn = 0;
  uint16_t anstieg = 0, schweif = 0;
  void wechsel(Zustand ziel, uint32_t jetzt) { phase = ziel; beginn = jetzt; }
  static uint16_t wert(float x) {
    return uint16_t(lroundf(minimum + (maximum - minimum) * x));
  }
};


}  // namespace Sternlicht
