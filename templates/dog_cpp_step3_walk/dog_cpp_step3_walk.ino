// Robot Dog Lesson 3: Walking Gait (Diagonal Trot) & Sitting
#include <ESP32Servo.h>

const int LEG_FL_PIN = 26;
const int LEG_FR_PIN = 33;
const int LEG_BL_PIN = 25;
const int LEG_BR_PIN = 32;

Servo legFL, legFR, legBL, legBR;

void setLegs(int fl, int fr, int bl, int br) {
  legFL.write(constrain(fl, 20, 160));
  legFR.write(constrain(fr, 20, 160));
  legBL.write(constrain(bl, 20, 160));
  legBR.write(constrain(br, 20, 160));
}

void standPose() {
  setLegs(90, 90, 90, 90);
}

void sitPose() {
  Serial.println("Robot Dog: Sitting down");
  setLegs(65, 115, 145, 35);
}

void walkForward(int steps) {
  Serial.println("Robot Dog: Walking forward...");
  for (int s = 0; s < steps; s++) {
    // Phase A: Swing Front-Left + Back-Right forward
    setLegs(115, 70, 70, 115);
    delay(240);
    // Phase B: Swing Front-Right + Back-Left forward
    setLegs(70, 115, 115, 70);
    delay(240);
  }
  standPose();
}

void setup() {
  Serial.begin(115200);
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  legFL.setPeriodHertz(50); legFR.setPeriodHertz(50);
  legBL.setPeriodHertz(50); legBR.setPeriodHertz(50);

  legFL.attach(LEG_FL_PIN, 500, 2400);
  legFR.attach(LEG_FR_PIN, 500, 2400);
  legBL.attach(LEG_BL_PIN, 500, 2400);
  legBR.attach(LEG_BR_PIN, 500, 2400);

  Serial.println("Robot Dog Gait Controller Ready!");
  standPose();
}

void loop() {
  walkForward(6);
  delay(800);
  sitPose();
  delay(2500);
}
