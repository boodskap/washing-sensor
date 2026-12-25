// Washing machine sensor: a puck that sticks to the outside of the machine, feels it shake, and
// tells the home receiver or a LoRaWAN gateway when the wash has finished. For a Seeed XIAO
// nRF52840 Sense, whose accelerometer is built in, with a Wio-SX1262 radio.
#include "sensor_node.h"

#include "vibration.h"
#include "wash_logic.h"

constexpr uint8_t FAULT_AFTER = 5;  // failed looks in a row before it says that it needs checking

struct State {
  bool running, finished, fault;
  bool operator!=(const State& o) const { return running != o.running || finished != o.finished || fault != o.fault; }
};

WashWatch wash;
State sent = {}, told = {};  // what the last report said, and what is known to have arrived
uint8_t failedLooks = 0;
uint32_t lastLook = 0;

State stateNow() { return {wash.running(), wash.finished(), failedLooks >= FAULT_AFTER}; }

void lookAtMachine() {
  lastLook = millis();
  const float shakeMg = vibration::measure();
  if (shakeMg < 0) {
    if (failedLooks < FAULT_AFTER) failedLooks++;
    return;
  }
  failedLooks = 0;
  wash.look(shakeMg, limitMg(setting(sensorlink::kSensitivity)), setting(sensorlink::kStillMin), lastLook);
}

void prepareSensor() {
  // Charge at 100 mA in place of 50, so that a 1000 mAh cell is full after a night on the charger.
  pinMode(PIN_CHARGING_CURRENT, OUTPUT);
  digitalWrite(PIN_CHARGING_CURRENT, LOW);
  pinMode(PIN_PDM_PWR, OUTPUT);  // the board's microphone is never used, so it stays off
  digitalWrite(PIN_PDM_PWR, LOW);
}

// sensor_node.h asks this every two seconds while the sensor sleeps.
bool reportNow() {
  if (millis() - lastLook >= LOOK_EVERY_MS) lookAtMachine();
  return stateNow() != told;
}

void measure(sensorlink::Report& report, float) {
  sent = stateNow();
  report.values.add(sensorlink::kFinished, sent.finished);
  report.values.add(sensorlink::kRunning, sent.running);
  report.values.add(sensorlink::kRunTime, wash.minutes());
  if (sent.fault) report.values.add(sensorlink::kSensorFault, 1);
}

void reported(bool delivered) {
  if (delivered) told = sent;
}

void setup() { beginNode(); }
void loop() { runNode(); }
