// Robot Dog Lesson 4: Mouth Jaw Servo & Barking Sounds
#include <ESP32Servo.h>
#include <Adafruit_NeoPixel.h>

const int LEG_FL_PIN = 26, LEG_FR_PIN = 33, LEG_BL_PIN = 25, LEG_BR_PIN = 32;
const int JAW_PIN = 27;    // Additional servo for opening/closing mouth
const int BUZZER_PIN = 13; // Piezo speaker / passive buzzer for barking
const int LED_PIN = 16;

Servo legFL, legFR, legBL, legBR, jawServo;
Adafruit_NeoPixel eyes(4, LED_PIN, NEO_GRB + NEO_KHZ800);

void setEyeColor(uint8_t r, uint8_t g, uint8_t b) {
  for (int i = 0; i < 4; i++) eyes.setPixelColor(i, eyes.Color(r, g, b));
  eyes.show();
}

void openMouth()  { jawServo.write(130); }
void closeMouth() { jawServo.write(25);  }

void bark() {
  Serial.println("WOOF! WOOF!");
  setEyeColor(0, 200, 255);
  for (int i = 0; i < 2; i++) {
    openMouth();
    for (int freq = 580; freq >= 260; freq -= 40) {
      tone(BUZZER_PIN, freq, 22);
      delay(20);
    }
    noTone(BUZZER_PIN);
    closeMouth();
    delay(140);
  }
  setEyeColor(0, 120, 60);
}

void sitAndBark() {
  legFL.write(65); legFR.write(115);
  legBL.write(145); legBR.write(35);
  delay(400);
  bark();
}

void setup() {
  Serial.begin(115200);
  eyes.begin();
  setEyeColor(0, 120, 60);

  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  legFL.setPeriodHertz(50); legFR.setPeriodHertz(50);
  legBL.setPeriodHertz(50); legBR.setPeriodHertz(50);
  jawServo.setPeriodHertz(50);

  legFL.attach(LEG_FL_PIN, 500, 2400);
  legFR.attach(LEG_FR_PIN, 500, 2400);
  legBL.attach(LEG_BL_PIN, 500, 2400);
  legBR.attach(LEG_BR_PIN, 500, 2400);
  jawServo.attach(JAW_PIN, 500, 2400);
  closeMouth();

  Serial.println("Robot Dog Mouth & Bark System Ready!");
}

void loop() {
  sitAndBark();
  delay(3000);
}
