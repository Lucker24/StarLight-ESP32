#pragma once
#include "Kanal.h"

// 0 Custom, 1 Natural, 2 Always on, 3 Twinkle, 4 Wave, 5 Nightfall, 6 Off.
// Brightness is the PWM ceiling in %. Speed is % except for Nightfall (minutes).
// Pulse is the Natural pulse ceiling as a percentage of the shooting star peak.
struct Scene { uint32_t mode, brightness, speed, count, pulse; };

struct Sky {
  void start(Scene s, uint32_t now) {
    if (s.brightness > 100) s.brightness = 100;
    if (s.count < 1 || s.count > AUSGAENGE) s.count = AUSGAENGE;
    if (!s.pulse) s.pulse = 30;
    if (s.pulse > 100) s.pulse = 100;
    if (s.mode == 5) {
      if (s.speed < 5) s.speed = 5;
      if (s.speed > 120) s.speed = 120;
    } else {
      if (s.speed < 25) s.speed = 25;
      if (s.speed > 200) s.speed = 200;
    }
    limit = (4095U * s.brightness + 50U) / 100U;
    normalPeak = (4095U * s.pulse + 50U) / 100U;
    // Editing brightness or tempo must not postpone the next shooting star.
    const bool keepStars = cfg.mode == 1 && s.mode == 1 && cfg.count == s.count;
    cfg = s;
    if (keepStars) return;
    epoch = now;
    expired = false;
    meteor = SternschnuppeV2{};
    if (s.mode == 1) {
      target = zufall(0, s.count - 1);
      schedule(now);
    }
    if (s.mode == 1 || s.mode == 3) {
      for (unsigned i = 0; i < s.count; ++i) {
        plan(stars[i], now);
        stars[i].begin -= zufall(0, stars[i].period - 1);
      }
    }
  }

  void frame(uint32_t now, uint16_t *duty) {
    for (unsigned i = cfg.count; i < AUSGAENGE; ++i) duty[i] = 0;
    if (cfg.mode == 1 || cfg.mode == 3) {
      for (unsigned i = 0; i < cfg.count; ++i) {
        Star &a = stars[i];
        if (now - a.begin >= a.period) plan(a, now);
        uint16_t level = PulsProfil::kurve(now - a.begin, a.rise, a.length, a.peak);
        if (cfg.mode == 1) {
          // The approved minimum stays fixed, even with a small pulse ceiling.
          level = PULSE_MIN + (level - PULSE_MIN) * uint32_t(normalPeak - PULSE_MIN)
                              / (PULSE_MAX - PULSE_MIN);
        }
        duty[i] = scale(level);
      }
      if (cfg.mode == 1) shootingStar(now, duty);
    } else if (cfg.mode == 4) {
      // Move one soft crest through the selected outputs, also across millis() wrap.
      const uint32_t period = paced(16000);
      uint32_t t = (now - epoch) % period;
      epoch = now - t;
      for (unsigned i = 0; i < cfg.count; ++i) {
        uint32_t phase = (t + period + period / 2 - i * period / cfg.count) % period;
        duty[i] = scale(PulsProfil::kurve(phase, period / 2, period, 4095));
      }
    } else {
      uint16_t value = 0;
      if (cfg.mode == 2) value = limit;
      if (cfg.mode == 5 && !expired) {
        const uint32_t duration = cfg.speed * 60000U;
        uint32_t t = now - epoch;
        if (t >= duration) expired = true; // stay dark after millis() wraps
        else if (limit) {
          float remaining = (duration - t) / float(duration);
          value = uint16_t(1 + (limit - 1) * remaining * remaining + 0.5f);
        }
      }
      for (unsigned i = 0; i < cfg.count; ++i) duty[i] = value;
    }
  }

 private:
  struct Star {
    uint32_t begin, rise, length, period;
    uint16_t peak;
  };
  Scene cfg{};
  Star stars[AUSGAENGE]{};
  uint16_t limit = 0, normalPeak = 0;
  uint32_t epoch = 0, interval = 0;
  bool expired = false, primed = false;
  unsigned target = 0;
  SternschnuppeV2 meteor{};

  uint16_t scale(uint16_t level) const {
    return uint16_t((uint32_t(level) * limit + 2047U) / 4095U);
  }
  uint32_t paced(uint32_t ms) const {
    return (ms * 100U + cfg.speed / 2) / cfg.speed;
  }
  void plan(Star &a, uint32_t now) {
    a.begin = now;
    if (cfg.mode == 1) {
      PulsProfil p{};
      p.planen(Modus::Natuerlich, PulsKonfiguration{});
      a.rise = paced(p.anstieg);
      a.length = a.period = paced(p.dauer);
      a.peak = p.spitze;
    } else {
      // Short bright attacks with a longer decay and independent idle times.
      a.rise = paced(zufall(140, 320));
      a.length = a.rise + paced(zufall(360, 900));
      a.period = a.length + paced(zufall(1000, 5000));
      a.peak = zufall(1400, 4095);
    }
  }
  void schedule(uint32_t now) {
    epoch = now;
    // Start-to-start in wall time. Reserve headroom inside the 120–500 s
    // window for frame jitter, the 180 ms hold and the first 100–160 ms rise.
    interval = zufall(12010, 49950) * 10U;
    primed = false;
  }
  void shootingStar(uint32_t now, uint16_t *duty) {
    if (!meteor.aktiv()) {
      const uint32_t t = now - epoch;
      if (t < interval - 1600U) return;
      if (!primed && t < interval - 100U) {
        // Bring the chosen LED down smoothly without interrupting its neighbors.
        float x = (interval - 100U - t) / 1500.0f;
        uint16_t low = scale(PULSE_MIN);
        duty[target] = low + uint16_t((duty[target] - low) * x * x * (3 - 2 * x) + 0.5f);
        return;
      }
      duty[target] = scale(PULSE_MIN);
      if (!primed || t < interval) {
        primed = true; // at least one full output frame at minimum before starting
        return;
      }
      meteor.starten(now, PULSE_MIN, zufall(100, 160), zufall(950, 1450));
      schedule(now);
    }
    duty[target] = scale(meteor.pwm(now));
    if (!meteor.aktiv()) {
      plan(stars[target], now);
      target = zufall(0, cfg.count - 1);
    }
  }
};

// Keep the old 5-word scene record for NVS compatibility. The caller's count
// never selects physical outputs. Only the live EIN switches own that choice.
inline uint16_t selectedMask(const Einstellung *led) {
  uint16_t mask=0;
  for(unsigned i=0;i<AUSGAENGE;i++) if(led[i].v[EIN]) mask|=uint16_t(1u<<i);
  return mask;
}
inline unsigned selectedCount(uint16_t mask) {
  unsigned n=0;
  for(;mask;mask&=mask-1)++n;
  return n;
}
struct SelectedSky {
  Sky fx{};
  uint16_t mask=0;
  void start(Scene s,uint32_t now,uint16_t selected) {
    mask=selected;
    s.count=selectedCount(mask);
    if(!s.count){fx=Sky{};return;}
    fx.start(s,now);
  }
  void frame(uint32_t now,uint16_t *duty) {
    // Pack the wave and meteor candidates densely, then scatter to real SIGs.
    uint16_t levels[AUSGAENGE]{};
    if(mask)fx.frame(now,levels);
    unsigned k=0;
    for(unsigned i=0;i<AUSGAENGE;i++)
      duty[i]=(mask&(1u<<i))?levels[k++]:0;
  }
};
