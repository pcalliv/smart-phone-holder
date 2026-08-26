# Smart Phone Holder

A phone holder that used an Arduino, an ultrasonic sensor, and a light-dependent resistor to monitor the user's distance from the device and the room's illumination. Feedback was provided through an LCD display, a buzzer, and an RGB LED.

## Overview

Built to ease the effects of prolonged phone use by helping users maintain healthy viewing habits through distance tracking and lighting alerts. The ultrasonic sensor tracks how far the phone is from the holder and the LDR tracks ambient light. If the room is too dark, the buzzer sounds and the LCD tells the user to turn on the lights or stop using the phone. The RGB LED gives a passive distance readout at all times: red for too close, green for a safe distance, and a mixed color for too far. In addition, the LCD also provides the exact distance reading.

## Features

- Real time distance measurement in inches and centimeters, shown on the LCD
- Low light detection that triggers a buzzer and LCD warning
- RGB LED distance zone indicator, always active regardless of light level
- Serial output of raw sensor readings for debugging

## Tech Stack

- Language: Arduino (C++)
- Sensors: ultrasonic sensor, photoresistor (LDR)
- Output: 16x2 I2C LCD, passive piezo buzzer, RGB LED

## Repository Structure

```
smart-phone-holder/
├── smart_phone_holder
│   ├──smart_phone_holder.ino
└── README.md
```

## How to Run

1. Wire up the components per the pin definitions at the top of the sketch:
   - Trig/Echo on pins 8/9 (ultrasonic)
   - Photoresistor on A0
   - Buzzer on pin 2
   - RGB LED on pins 5/6/7
   - LCD via I2C, address 0x27
2. Install the `LiquidCrystal_I2C` library in the Arduino IDE.
3. Upload the sketch.

## What I Learned / Challenges

My initial plan for the phone holder was to have wheels and another ultrasonic sensor at the back to sense whether it was about to fall. Creating the prototype for my initial idea helped me decide on which features I should keep. The initial prototype was big and bulky, as the actual phone holder was placed at the front of the prototype, instead of on top like the final. In addition, the added wheels and motors needed to have their own batteries to run, so there were a lot of power switches added, which further complicated the circuit. So for the next prototype, I decided to simplify it by concentrating on the main features of distance and light detection.

Regarding the final prototype, the smaller box made connecting the wires a bit hard, so I had to choose whether I should use longer wires for ease of connection or shorter ones to keep the inside tidy. I also had to make sure that no wires are exposed and that none of them can touch each other. This project also helped me learn a lot about soldering small components and making sure that they are connected to each other properly.

## Status

Small working prototype. Built for a school project with combining multiple sensor types and output feedback on one board.

## License

MIT
