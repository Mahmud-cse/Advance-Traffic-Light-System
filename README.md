# 🚦 Smart Traffic Light System

Arduino-based traffic light with pedestrian crossing and countdown display.

![Traffic Light System](./images/circuit.jpg)

## Features

- **Automatic cycling**: Green (10s) → Yellow (5s) → Red + Ped Green (7s)
- **Pedestrian button**: Speeds up cycle after 3s minimum
- **Countdown display**: Shows wait time on 7-segment display

## Components

- Arduino Uno
- 5× LEDs (3 car + 2 pedestrian)
- 1× Seven-segment display (common cathode)
- 1× Push button
- 12× 220Ω resistors
- Breadboard & wires

## Pin Configuration

| Component | Pin |
|-----------|-----|
| Car Red/Yellow/Green | 9/10/11 |
| Ped Red/Green | 8/13 |
| Button | 5 |
| 7-Segment (A-G) | A0-A5, 2 |

## How It Works

1. **Normal**: Lights cycle automatically
2. **Button pressed**: Skips to yellow after 3s (safety minimum)
3. **Display**: Shows countdown when pedestrians wait, off when crossing

## Installation

1. Wire components according to pin table
2. Upload code to Arduino
3. Press button to request crossing

![Demo](./images/demo.gif)

## Author

**S M Mahmud Hasan** - November 2025
