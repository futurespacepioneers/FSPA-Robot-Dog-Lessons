# Robot Dog Lesson 5 (MicroPython): Wireless Robot Dog API (Stand, Sit, Walk, Bark)
import uasyncio as asyncio
import ujson
import network
from machine import Pin, PWM

WIFI_SSID = "YOUR_WIFI_SSID"
WIFI_PASSWORD = "YOUR_WIFI_PASSWORD"

leg_fl = PWM(Pin(26), freq=50)
leg_fr = PWM(Pin(33), freq=50)
leg_bl = PWM(Pin(25), freq=50)
leg_br = PWM(Pin(32), freq=50)
jaw = PWM(Pin(27), freq=50)
buzzer = PWM(Pin(13), freq=440, duty_u16=0)

state = {"action": "stand", "walking": False}

def set_servo(pwm, angle):
    pwm.duty_ns(int((500 + (max(0, min(180, angle)) / 180.0) * 1900) * 1000))

def set_legs(fl, fr, bl, br):
    set_servo(leg_fl, fl); set_servo(leg_fr, fr)
    set_servo(leg_bl, bl); set_servo(leg_br, br)

async def bark():
    for _ in range(2):
        set_servo(jaw, 130)
        for freq in range(580, 240, -40):
            buzzer.freq(freq); buzzer.duty_u16(24000)
            await asyncio.sleep_ms(20)
        buzzer.duty_u16(0)
        set_servo(jaw, 25)
        await asyncio.sleep_ms(120)

async def handle_client(reader, writer):
    try:
        req = await reader.read(2048)
        head, _, body = req.partition(b"\r\n\r\n")
        method, path, _ = head.decode().split("\r\n")[0].split(" ", 2)
        if method == "OPTIONS":
            resp, code = "", "204 No Content"
        elif path == "/api/dog/action" and method == "POST":
            act = ujson.loads(body.decode()).get("action", "stand")
            if act == "stand": state["walking"] = False; state["action"] = "stand"; set_legs(90, 90, 90, 90)
            elif act == "sit": state["walking"] = False; state["action"] = "sit"; set_legs(65, 115, 145, 35)
            elif act == "walk": state["walking"] = True; state["action"] = "walk"
            elif act == "bark": await bark()
            elif act == "estop": state["walking"] = False; state["action"] = "stand"; set_legs(90, 90, 90, 90); buzzer.duty_u16(0)
            resp, code = ujson.dumps(state), "200 OK"
        else:
            resp, code = ujson.dumps({"device": "ESP32 Robot Dog (MicroPython)", **state}), "200 OK"
        cors = "Access-Control-Allow-Origin: *\r\nAccess-Control-Allow-Methods: GET, POST, OPTIONS\r\nAccess-Control-Allow-Headers: Content-Type\r\n"
        writer.write(f"HTTP/1.1 {code}\r\nContent-Type: application/json\r\n{cors}Content-Length: {len(resp)}\r\n\r\n{resp}".encode())
        await writer.drain()
    finally:
        writer.close()

async def walk_loop():
    phase = False
    while True:
        if state["walking"]:
            phase = not phase
            set_legs(115, 70, 70, 115) if phase else set_legs(70, 115, 115, 70)
        await asyncio.sleep_ms(240)

async def main():
    wlan = network.WLAN(network.STA_IF); wlan.active(True)
    wlan.connect(WIFI_SSID, WIFI_PASSWORD)
    while not wlan.isconnected(): await asyncio.sleep(0.5)
    print("IP Address:", wlan.ifconfig()[0])
    print("Robot Dog API & WebSocket server online!")
    await asyncio.start_server(handle_client, "0.0.0.0", 80)
    await walk_loop()

asyncio.run(main())
