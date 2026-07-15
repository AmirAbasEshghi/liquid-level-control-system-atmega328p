# Liquid Level Control System using ATmega328P

A microcontroller-based liquid level monitoring and control system developed using **ATmega328P**, **CodeVisionAVR**, and **Proteus 8 Professional**.

This project was implemented as part of the **Microprocessor and Assembly Language** course.

---

## Features

- Real-time liquid level measurement using an ultrasonic sensor (SRF04)
- Automatic maintenance of the tank level at **70%**
- Automatic inlet and outlet valve control
- Filling time estimation with countdown timer
- Low-level alarm using LED and buzzer
- Manual discharge mode via external interrupt (INT0)
- Flow meter pulse counting using INT1
- Real-time status display on a 16×2 LCD

---

## Hardware

- ATmega328P
- SRF04 Ultrasonic Sensor
- 16×2 LCD
- L293D Motor Driver
- DC Motors (Valve Simulation)
- Push Button
- LED
- Buzzer

---

## How to Run

1. Open the Proteus project.
2. Compile the source code in **CodeVisionAVR**.
3. Load the generated `.hex` file into the ATmega328P.
4. Start the simulation.

---

## Technologies

- C
- AVR ATmega328P
- CodeVisionAVR
- Proteus 8 Professional

---

## Author

**AmirAbbas Eshghi**
