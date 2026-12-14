// Robot Dog Lesson 2: 4-Leg Servo Centering, Stand & Sit Poses
#include <ESP32Servo.h>

const int LEG_FL_PIN = 26; // Front-Left leg servo
const int LEG_FR_PIN = 33; // Front-Right leg servo
const int LEG_BL_PIN = 25; // Back-Left leg servo
const int LEG_BR_PIN = 32; // Back-Right leg servo

Servo legFL, legFR, legBL, legBR;

void setLegs(int fl, int fr, int bl, int br) {
  legFL.write(constrain(fl, 20, 160));
  legFR.write(constrain(fr, 20, 160));
  legBL.write(constrain(bl, 20, 160));
  legBR.write(constrain(br, 20, 160));
}

void standPose() {
  Serial.println("Pose: STAND");
  setLegs(90, 90, 90, 90);
}

void sitPose() {
  Serial.println("Pose: SIT");
  // Front legs stay upright, back legs tuck down to sit
  setLegs(65, 115, 145, 35);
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

  Serial.println("Robot Dog Leg Servos Ready!");
  standPose();
}

void loop() {
  standPose();
  delay(2000);
  sitPose();
  delay(2000);
}
