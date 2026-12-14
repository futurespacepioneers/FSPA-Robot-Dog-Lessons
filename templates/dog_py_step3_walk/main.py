# Robot Dog Lesson 3 (MicroPython): Walking Gait & Sitting
import time
from machine import Pin, PWM

leg_fl = PWM(Pin(26), freq=50)
leg_fr = PWM(Pin(33), freq=50)
leg_bl = PWM(Pin(25), freq=50)
leg_br = PWM(Pin(32), freq=50)

def set_servo(pwm, angle):
    angle = max(20, min(160, int(angle)))
    pwm.duty_ns(int((500 + (angle / 180.0) * 1900) * 1000))

def set_legs(fl, fr, bl, br):
    set_servo(leg_fl, fl); set_servo(leg_fr, fr)
    set_servo(leg_bl, bl); set_servo(leg_br, br)

def walk_forward(steps=6):
    print("Robot Dog: Walking forward...")
    for _ in range(steps):
        set_legs(115, 70, 70, 115)
        time.sleep_ms(240)
        set_legs(70, 115, 115, 70)
        time.sleep_ms(240)
    set_legs(90, 90, 90, 90)

print("Robot Dog Gait Controller Ready!")
while True:
    walk_forward(6)
    time.sleep(0.8)
    print("Robot Dog: Sitting down")
    set_legs(65, 115, 145, 35)
    time.sleep(2.5)
