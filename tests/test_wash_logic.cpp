// Plays made-up washes to the logic. The strengths are guesses, not measurements of real machines.
#include "../firmware/washing_sensor/shake_math.h"
#include "../firmware/washing_sensor/wash_logic.h"

#include <cstdio>
#include <cstdlib>
#include <vector>

#define CHECK(x) do { if (!(x)) { printf("Line %d: %s\n", __LINE__, #x); exit(1); } } while (0)

struct Phase {
  int minutes;
  float mg;     // how hard it shakes
  int percent;  // of the looks in which it moves at all
};
const Phase WASH = {25, 25, 75}, SPIN = {3, 90, 100}, FILL = {3, 2, 0}, RINSE = {5, 25, 75}, LONG_SPIN = {12, 120, 100}, LOOSEN = {2, 25, 60};

struct Player {
  WashWatch wash;
  uint32_t now;
  int still = 8, starts = 0, ends = 0;
  float limit = limitMg(6);
  uint32_t endAt = 0;
  explicit Player(uint32_t t0) : now(t0) {}

  void play(const Phase& p) {
    for (int i = 0; i < p.minutes * 3; i++) {
      const bool moves = rand() % 100 < p.percent;
      const float mg = moves ? p.mg * (0.7f + 0.6f * (rand() % 100) / 100) : 1 + rand() % 100 / 100.0f;
      const bool ran = wash.running(), was = wash.finished();
      wash.look(mg, limit, still, now);
      if (!ran && wash.running()) starts++;
      if (!was && wash.finished()) {
        ends++;
        endAt = now;
      }
      now += LOOK_EVERY_MS;
    }
  }
  void play(const std::vector<Phase>& all) {
    for (const Phase& p : all) play(p);
  }
};

int main() {
  // Gravity drops out, whichever way up it is, and a sine of 100 steps gives 71.
  ShakeMeter quiet, sine;
  for (int i = 0; i < 100; i++) {
    quiet.add(-5000, 300, 32767);
    sine.add(8192 + lroundf(100 * sinf(i * 2 * 3.14159265f / 20)), -4000, 0);
  }
  CHECK(quiet.steps() == 0 && fabsf(sine.steps() - 70.7f) < 1 && ShakeMeter().steps() == 0);
  ShakeMeter wild;
  for (int i = 0; i < 1000; i++) wild.add(i % 2 ? 32767 : -32768, i % 2 ? 32767 : -32768, i % 2 ? 32767 : -32768);
  CHECK(fabsf(wild.steps() - 32767.5f * sqrtf(3)) < 5);
  CHECK(limitMg(-3) == 80 && limitMg(1) == 80 && limitMg(10) == 5 && limitMg(99) == 5);

  for (uint32_t t0 : {0u, 0xFFFFFFFFu - 40 * MINUTE_MS}) {  // the second one: the clock starts over
    for (int seed = 0; seed < 300; seed++) {
      srand(seed);
      // An ordinary wash with a soak of 15 minutes: told once, soon after the end.
      Player p(t0);
      p.play({{30, 2, 0}, WASH, {15, 2, 0}, WASH, SPIN, FILL, RINSE, SPIN, FILL, RINSE, LONG_SPIN, LOOSEN});
      const uint32_t end = p.now;
      CHECK(p.starts == 1 && p.ends == 0 && p.wash.running());
      p.play({30, 2, 0});
      CHECK(p.ends == 1 && p.wash.finished() && !p.wash.running());
      CHECK(p.endAt - end <= 9 * MINUTE_MS);
      const uint32_t minutes = p.wash.minutes();
      CHECK(minutes >= 95 && minutes <= 102);
      // Somebody empties it: no longer "finished". A thorough job may look like a start for a
      // while, but it is not told as a finished wash.
      p.play({4, 60, 60});
      p.play({60, 2, 0});
      CHECK(!p.wash.finished() && !p.wash.running() && p.ends == 1);
      p.starts = 1;
      // The next load
      p.play({WASH, LONG_SPIN, {20, 2, 0}});
      CHECK(p.starts == 2 && p.ends == 2);
      // Nobody comes: it stops saying so after 6 hours.
      p.play({350, 2, 0});
      CHECK(!p.wash.finished());

      // Without a spin it waits three times as long, and then tells it too.
      Player tub(t0);
      tub.play({WASH, {20, 2, 0}});
      CHECK(tub.wash.running());
      tub.play({10, 2, 0});
      CHECK(tub.ends == 1);

      // Knocks, a passing truck and a shaky room now and then are not a wash.
      Player idle(t0);
      idle.play({24 * 60, 60, 4});
      CHECK(idle.starts == 0);
      // Loading the machine and leaving is not one either.
      idle.play({{60, 2, 0}, {4, 60, 60}, {60, 2, 0}});
      CHECK(idle.ends == 0);
    }
  }
  puts("Wash logic: all good");
}
