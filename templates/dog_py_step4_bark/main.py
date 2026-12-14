# Robot Dog Lesson 4 (MicroPython): Mouth Servo & Barking Sounds
import time
from machine import Pin, PWM

leg_fl = PWM(Pin(26), freq=50)
leg_fr = PWM(Pin(33), freq=50)
leg_bl = PWM(Pin(25), freq=50)
leg_br = PWM(Pin(32), freq=50)
jaw = PWM(Pin(27), freq=50)
buzzer = PWM(Pin(13), freq=440, duty_u16=0)

def set_servo(pwm, angle):
    pwm.duty_ns(int((500 + (max(0, min(180, angle)) / 180.0) * 1900) * 1000))

def bark():
    print("WOOF! WOOF!")
    for _ in range(2):
        set_servo(jaw, 130)
        for freq in range(580, 240, -40):
            buzzer.freq(freq)
            buzzer.duty_u16(24000)
            time.sleep_ms(20)
        buzzer.duty_u16(0)
        set_servo(jaw, 25)
        time.sleep_ms(140)

print("Robot Dog Mouth & Bark System Ready!")
while True:
    set_servo(leg_fl, 65); set_servo(leg_fr, 115)
    set_servo(leg_bl, 145); set_servo(leg_br, 35)
    time.sleep(0.4)
    bark()
    time.sleep(3)
