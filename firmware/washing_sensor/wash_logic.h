// Decides whether the machine is running or has finished, without any Arduino code, so that it can
// be tested on a computer. It gets one look at the shaking every 20 seconds.
#pragma once
#include <stdint.h>

constexpr uint32_t LOOK_EVERY_MS = 20000;
constexpr uint32_t MINUTE_MS = 60000;
constexpr int START_WINDOW = 15, START_MOVES = 8;    // 8 of the last 15 looks shake: it has started
constexpr uint32_t SHORTEST_RUN_MIN = 6;             // anything shorter was not a wash
constexpr float SPIN_TIMES = 2.0f;                   // a spin shakes at least twice as hard as the average
constexpr int SPIN_LOOKS = 3;                        // for this many looks in a row
constexpr uint32_t AFTER_SPIN_MS = 5 * MINUTE_MS;    // loosening the laundry after a spin still counts as the end
constexpr int32_t NO_SPIN_TIMES = 3;                 // without a spin, wait this many times longer
constexpr int UNLOAD_MOVES = 2;                      // shakes after the end that mean somebody is there
constexpr uint32_t FORGET_MS = 6 * 60 * MINUTE_MS;   // stop saying "finished" after 6 hours

// The least shaking that counts as moving, in thousandths of g, for a sensitivity of 1 to 10.
inline float limitMg(int32_t sensitivity) {
  static const float limits[10] = {80, 56, 40, 28, 20, 14, 10, 8, 6, 5};
  return limits[sensitivity < 1 ? 0 : sensitivity > 10 ? 9 : sensitivity - 1];
}

class WashWatch {
 public:
  bool running() const { return running_; }
  bool finished() const { return finished_; }
  // Length of this wash so far, or of the last one
  uint32_t minutes() const { return ((running_ ? lastMove_ : endedAt_) - startedAt_) / MINUTE_MS; }

  void look(float shakeMg, float limit, int32_t stillMinutes, uint32_t now) {
    const bool moving = shakeMg >= limit;
    history_ = (history_ << 1 | moving) & ((1u << START_WINDOW) - 1);
    if (running_) return whileRunning(moving, shakeMg, stillMinutes, now);
    if (moving && count(history_) >= START_MOVES) return start(shakeMg, now);
    if (finished_ && (count(history_) >= UNLOAD_MOVES || now - finishedAt_ >= FORGET_MS)) finished_ = false;
  }

 private:
  static int count(uint32_t bits) {
    int n = 0;
    for (; bits; bits &= bits - 1) n++;
    return n;
  }

  void start(float shakeMg, uint32_t now) {
    running_ = true;
    finished_ = false;
    int oldest = START_WINDOW - 1;
    while (!(history_ >> oldest & 1)) oldest--;
    startedAt_ = now - oldest * LOOK_EVERY_MS;
    lastMove_ = now;
    average_ = shakeMg;
    moves_ = 1;
    strong_ = 0;
    spun_ = false;
  }

  void whileRunning(bool moving, float shakeMg, int32_t stillMinutes, uint32_t now) {
    if (moving) {
      lastMove_ = now;
      const bool strong = moves_ >= START_WINDOW && shakeMg >= SPIN_TIMES * average_;
      strong_ = strong ? strong_ + 1 : 0;
      if (strong_ >= SPIN_LOOKS) {
        spun_ = true;
        lastSpin_ = now;
      }
      if (moves_ < 64) moves_++;
      // A spin hardly moves the average, so that a long one still stands out from the washing.
      average_ += (shakeMg - average_) / (strong ? 256 : moves_);
      return;
    }
    strong_ = 0;
    // Washes end with a spin. Standing still without one is more likely soaking or filling.
    const bool atTheEnd = spun_ && lastMove_ - lastSpin_ <= AFTER_SPIN_MS;
    const uint32_t wait = stillMinutes * (atTheEnd ? 1 : NO_SPIN_TIMES) * MINUTE_MS;
    if (now - lastMove_ < wait) return;
    running_ = false;
    endedAt_ = lastMove_;
    finished_ = minutes() >= SHORTEST_RUN_MIN;
    finishedAt_ = now;
    history_ = 0;
  }

  bool running_ = false, finished_ = false, spun_ = false;
  uint32_t history_ = 0;  // the last looks, one bit each
  uint32_t startedAt_ = 0, endedAt_ = 0, lastMove_ = 0, lastSpin_ = 0, finishedAt_ = 0;
  float average_ = 0;
  int moves_ = 0, strong_ = 0;
};
