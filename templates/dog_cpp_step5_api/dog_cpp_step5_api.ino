// Robot Dog Lesson 5: Wireless Robot Dog API (Stand, Sit, Walk, Bark)
#include <WiFi.h>
#include <WiFiManager.h>
#include <ESPAsyncWebServer.h>
#include <ESPmDNS.h>
#include <ESP32Servo.h>
#include <Adafruit_NeoPixel.h>
#include <ArduinoJson.h>

const int LEG_FL_PIN = 26, LEG_FR_PIN = 33, LEG_BL_PIN = 25, LEG_BR_PIN = 32;
const int JAW_PIN = 27, BUZZER_PIN = 13, LED_PIN = 16;

Servo legFL, legFR, legBL, legBR, jawServo;
Adafruit_NeoPixel eyes(4, LED_PIN, NEO_GRB + NEO_KHZ800);
AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

String currentAction = "stand";
volatile bool walkActive = false;
volatile bool barkPending = false;
unsigned long lastStepMs = 0;
bool trotPhase = false;

void setEyes(uint8_t r, uint8_t g, uint8_t b) {
  for (int i = 0; i < 4; i++) eyes.setPixelColor(i, eyes.Color(r, g, b));
  eyes.show();
}

void setLegs(int fl, int fr, int bl, int br) {
  legFL.write(constrain(fl, 20, 160));
  legFR.write(constrain(fr, 20, 160));
  legBL.write(constrain(bl, 20, 160));
  legBR.write(constrain(br, 20, 160));
}

void standPose() { walkActive = false; currentAction = "stand"; setLegs(90, 90, 90, 90); }
void sitPose()   { walkActive = false; currentAction = "sit";   setLegs(65, 115, 145, 35); }

void performBark() {
  setEyes(0, 220, 255);
  for (int i = 0; i < 2; i++) {
    jawServo.write(130);
    for (int f = 580; f >= 260; f -= 40) { tone(BUZZER_PIN, f, 20); delay(18); }
    noTone(BUZZER_PIN);
    jawServo.write(25);
    delay(120);
  }
  setEyes(0, 173, 181);
}

void triggerAction(const String& act) {
  if (act == "stand") standPose();
  else if (act == "sit") sitPose();
  else if (act == "walk") { walkActive = true; currentAction = "walk"; }
  else if (act == "bark") { barkPending = true; }
  else if (act == "estop") { walkActive = false; standPose(); noTone(BUZZER_PIN); }
  ws.textAll("DOG:" + currentAction);
}

String statusJson() {
  JsonDocument doc;
  doc["device"] = "ESP32 Robot Dog";
  doc["action"] = currentAction;
  doc["ip"] = WiFi.localIP().toString();
  String out;
  serializeJson(doc, out);
  return out;
}

void setup() {
  Serial.begin(115200);
  eyes.begin(); setEyes(200, 150, 0);

  ESP32PWM::allocateTimer(0); ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2); ESP32PWM::allocateTimer(3);
  legFL.setPeriodHertz(50); legFR.setPeriodHertz(50);
  legBL.setPeriodHertz(50); legBR.setPeriodHertz(50);
  jawServo.setPeriodHertz(50);
  legFL.attach(LEG_FL_PIN, 500, 2400); legFR.attach(LEG_FR_PIN, 500, 2400);
  legBL.attach(LEG_BL_PIN, 500, 2400); legBR.attach(LEG_BR_PIN, 500, 2400);
  jawServo.attach(JAW_PIN, 500, 2400);
  standPose();
  jawServo.write(25);

  WiFi.mode(WIFI_STA);
  WiFiManager wm;
  if (!wm.autoConnect("ESP32_RobotDog_Config", "password123")) ESP.restart();
  Serial.print("IP Address: "); Serial.println(WiFi.localIP());
  MDNS.begin("mysatellite");

  DefaultHeaders::Instance().addHeader("Access-Control-Allow-Origin", "*");
  DefaultHeaders::Instance().addHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  DefaultHeaders::Instance().addHeader("Access-Control-Allow-Headers", "Content-Type");

  ws.onEvent([](AsyncWebSocket*, AsyncWebSocketClient* c, AwsEventType t, void*, uint8_t* d, size_t len) {
    if (t == WS_EVT_CONNECT) c->text("DOG:" + currentAction);
    else if (t == WS_EVT_DATA) {
      String msg = String((char*)d).substring(0, len);
      if (msg.startsWith("DOG:")) triggerAction(msg.substring(4));
      else if (msg == "ESTOP:ALL") triggerAction("estop");
    }
  });
  server.addHandler(&ws);

  server.on("/api/status", HTTP_GET, [](AsyncWebServerRequest* r) { r->send(200, "application/json", statusJson()); });
  server.on("/api/estop", HTTP_POST, [](AsyncWebServerRequest* r) { triggerAction("estop"); r->send(200, "application/json", "{\"estop\":true}"); });
  server.on("/api/dog/action", HTTP_POST, [](AsyncWebServerRequest*) {}, nullptr,
    [](AsyncWebServerRequest* r, uint8_t* data, size_t len, size_t, size_t) {
      JsonDocument doc;
      if (deserializeJson(doc, data, len) == DeserializationError::Ok) {
        triggerAction(doc["action"] | "stand");
        r->send(200, "application/json", statusJson());
      } else r->send(400, "application/json", "{\"error\":\"Invalid JSON\"}");
    });
  server.onNotFound([](AsyncWebServerRequest* r) {
    if (r->method() == HTTP_OPTIONS) r->send(204); else r->send(404);
  });
  server.begin();
  setEyes(0, 173, 181);
  Serial.println("Robot Dog API & WebSocket server online!");
}

void loop() {
  ws.cleanupClients();
  if (barkPending) {
    barkPending = false;
    performBark();
  }
  if (walkActive && millis() - lastStepMs >= 240) {
    lastStepMs = millis();
    trotPhase = !trotPhase;
    if (trotPhase) setLegs(115, 70, 70, 115);
    else setLegs(70, 115, 115, 70);
  }
}
