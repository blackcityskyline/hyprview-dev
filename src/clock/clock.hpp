#pragma once

#include "clocks.hpp"

#include <string>

namespace hyprview::clock {

class Clock {
  public:
    void begin() { m_t.begin(); }

    void reset() { m_t = anim::Tween{}; }
    void seek(double frac, double durMs) { m_t.seek(frac, durMs); }
    void pinEnd(double durMs) { m_t.pinEnd(durMs); }
    bool done(double durMs) const { return m_t.done(durMs); }
    double raw(double durMs) const { return m_t.raw(durMs); }

    void compensateStall(double gapMs, double durMs) {
      m_t.compensateStall(gapMs, durMs);
    }

  private:
    anim::Tween m_t;
};

// Every tween lives here: "is anything still moving" is one question of one object.
class Clocks {
  public:
    Clock master;
    Clock tiles;    // the glide every tile rides; retargeted on any layout change
    Clock rebuild;
    Clock strip;
    Clock dragLift;
    Clock dragShrink;
    Clock newCard;
    Clock menu;
    Clock quickLook;

    // Snapshotted at the glide's start: a live config cannot retime a running animation.
    double tileMs = 0.0;
    std::string tileCurve;
    double quickLookMs = 0.0;
    std::string quickLookCurve;

    [[nodiscard]] bool anyRunning(double rebuildEntryMs, double rebuildGhostMs,
                                  double stripMs) const;
};

} // namespace hyprview::clock
