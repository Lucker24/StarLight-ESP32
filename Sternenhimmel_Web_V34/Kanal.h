#pragma once
#include "SternenhimmelModi.h"
using namespace Sternlicht;
constexpr unsigned AUSGAENGE = 16;
enum Feld : uint8_t { EIN, ART, UNTEN, OBEN, AUF, AB, AUF2, AB2, RUHE, AUFPROZ, ABPROZ,
  MINPULSE, MAXPULSE, METEORPWM, RMIN, RMAX, SMIN, SMAX, FELDER };
struct Einstellung { uint32_t v[FELDER]; };
constexpr Einstellung standardwerte[6] = {
  {{1,1,16,410,0,0,1232,1568,2600,100,100,5,19,4095,100,160,950,1450}},
  {{1,2,16,246,6000,6000,1232,1568,2600,100,100,5,19,4095,100,160,950,1450}},
  {{1,3,16,327,4000,4000,1232,1568,2600,100,100,5,19,4095,100,160,950,1450}},
  {{1,4,16,350,1118,1482,1232,1568,2600,100,100,5,19,4095,100,160,950,1450}},
  {{1,5,16,369,1500,6500,1232,1568,2600,100,100,5,19,4095,100,160,950,1450}},
  {{1,6,16,410,3150,3150,1232,1568,2600,100,100,5,19,4095,100,160,950,1450}}
};
inline bool gleich(const Einstellung &a, const Einstellung &b) {
  return memcmp(&a,&b,sizeof(a)) == 0;
}
inline bool imBereich(uint32_t n,uint32_t a,uint32_t b) { return n>=a && n<=b; }
inline bool gueltig(const Einstellung &e) {
  const auto *v=e.v;
  if (v[EIN]>1 || !imBereich(v[ART],1,6) || v[UNTEN]>=v[OBEN] || v[OBEN]>4095) return false;
  const uint32_t mindest = v[ART]==3 ? 1000 : 100;
  for (int i=AUF;i<=AB;i++)
    if (!(v[ART]==1 && !v[i]) && !imBereich(v[i],mindest,60000)) return false;
  return imBereich(v[AUF2],100,60000) && imBereich(v[AB2],100,60000) && v[RUHE]<=60000 &&
    imBereich(v[AUFPROZ],10,1000) && imBereich(v[ABPROZ],10,1000) &&
    imBereich(v[MINPULSE],1,100) && imBereich(v[MAXPULSE],v[MINPULSE],100) &&
    imBereich(v[METEORPWM],v[OBEN],4095) && imBereich(v[RMIN],100,160) &&
    imBereich(v[RMAX],v[RMIN],160) && imBereich(v[SMIN],950,1450) && imBereich(v[SMAX],v[SMIN],1450);
}
inline uint32_t zufall(uint32_t lo,uint32_t hi) { return lo + esp_random()%(hi-lo+1); }
struct Kanal {
  Einstellung e{};
  PulsProfil puls{};
  SternschnuppeV2 stern{};
  uint32_t anfang=0, wechselStart=0, rest=1, zaehler=0;
  uint16_t ausgabe=0, von=0, maxGelesen=0;
  bool wechsel=false, vorgemerkt=false, fertig=false;

  void planen(uint32_t jetzt) {
    const auto *v=e.v;
    PulsKonfiguration k;
    const auto m=Modus(v[ART]);
    if (m!=Modus::Meteor) {
      k.setzeZeiten(m,{v[AUF],v[AB],uint16_t(v[AUF]?100:v[AUFPROZ]),uint16_t(v[AB]?100:v[ABPROZ])});
      if (m==Modus::Doppel) {
        k.setzeZeiten(m,{v[AUF2],v[AB2],100,100},true);
        k.pauseMs=v[RUHE];
      }
    }
    puls.planen(m,k);
    if (m==Modus::Meteor) { puls.anstieg=v[AUF]; puls.dauer=v[AUF]+v[AB]; }
    anfang=jetzt;
  }
  void setzen(const Einstellung &neu, uint32_t jetzt) {
    e=neu;
    stern=SternschnuppeV2();
    vorgemerkt=false; fertig=false; rest=1; maxGelesen=0;
    von=ausgabe; wechselStart=jetzt; wechsel=bool(e.v[EIN]);
  }
  uint16_t skaliert(uint16_t wert,uint32_t skala,uint32_t grenze) const {
    // Gleiche Endpunkte wie in der Bibliothek, auch bei anderer Grundhelligkeit.
    uint32_t lo=e.v[UNTEN];
    uint32_t x=wert>PULSE_MIN ? wert-PULSE_MIN : 0;
    if (x>skala-PULSE_MIN) x=skala-PULSE_MIN;
    return lo + (x*(grenze-lo)+(skala-PULSE_MIN)/2)/(skala-PULSE_MIN);
  }
  uint16_t soll(uint32_t jetzt) {
    const auto *v=e.v;
    if (!v[EIN]) return 0;
    if (wechsel) {
      uint32_t dt=jetzt-wechselStart;
      if (dt<400) return (von*(400-dt)+v[UNTEN]*dt+200)/400;
      wechsel=false; planen(jetzt); return v[UNTEN];
    }
    if (stern.aktiv()) {
      uint16_t wert=stern.pwm(jetzt);
      if (!stern.aktiv()) { rest=zufall(v[MINPULSE],v[MAXPULSE]); planen(jetzt); ++zaehler; }
      return skaliert(wert,4095,v[METEORPWM]);
    }
    uint32_t t=jetzt-anfang;
    if (t<puls.dauer) {
      int index;
      return skaliert(puls.wert(t,index),standardwerte[v[ART]-1].v[OBEN],v[OBEN]);
    }
    // Erst Minimum am Treiber bestaetigen, dann ggf. den Effekt vormerken.
    fertig=true;
    return v[UNTEN];
  }
  void bestaetigt(uint32_t jetzt,uint16_t wert) {
    ausgabe=wert;
    if (wert>maxGelesen) maxGelesen=wert;
    if (!fertig) return;
    fertig=false;
    const auto *v=e.v;
    if (v[ART]==6 && wert==v[UNTEN] && (vorgemerkt || rest<=1)) {
      vorgemerkt=false;
      // Bibliothek rechnet auf 16..4095. Die Ausgabe skaliert auf die Kanalgrenzen.
      stern.starten(jetzt,PULSE_MIN,zufall(v[RMIN],v[RMAX]),zufall(v[SMIN],v[SMAX]));
    } else {
      if (v[ART]==6 && rest>1) --rest;
      ++zaehler; planen(jetzt);
    }
  }
};
