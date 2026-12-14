# Robot Dog Lesson 2 (MicroPython): 4-Leg Servos — Stand & Sit Poses
import time
from machine import Pin, PWM

leg_fl = PWM(Pin(26), freq=50)
leg_fr = PWM(Pin(33), freq=50)
leg_bl = PWM(Pin(25), freq=50)
leg_br = PWM(Pin(32), freq=50)

def set_servo(pwm, angle):
    angle = max(20, min(160, int(angle)))
    us = 500 + (angle / 180.0) * 1900
    pwm.duty_ns(int(us * 1000))

def set_legs(fl, fr, bl, br):
    set_servo(leg_fl, fl)
    set_servo(leg_fr, fr)
    set_servo(leg_bl, bl)
    set_servo(leg_br, br)

def stand_pose():
    print("Pose: STAND")
    set_legs(90, 90, 90, 90)

def sit_pose():
    print("Pose: SIT")
    set_legs(65, 115, 145, 35)

print("Robot Dog Leg Servos Ready!")
while True:
    stand_pose()
    time.sleep(2)
    sit_pose()
    time.sleep(2)
