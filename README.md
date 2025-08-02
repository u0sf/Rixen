# Rixen - Interactive LED Matrix Face

An interactive LED matrix face project that responds to proximity and touch interactions. The face displays different expressions based on sensor inputs, creating an engaging interactive experience.

## Features

- **Interactive Expressions**: The LED matrix displays various facial expressions including happy, angry, sleepy, excited, and neutral
- **Proximity Detection**: Uses ultrasonic sensor to detect when someone is nearby
- **Touch Interaction**: Responds to touch input with excited expression
- **Automatic State Management**: Transitions between different states based on sensor inputs
- **Animation Effects**: Includes blinking and smile animations for more dynamic interactions

## Hardware Components

- ESP32 Development Board
- MAX7219 LED Matrix (8x8)
- HC-SR04 Ultrasonic Sensor
- Touch Button
- RGB LED (optional)

## Pin Connections

| Component | ESP32 Pin |
|-----------|-----------|
| LED Matrix DIN | GPIO 23 |
| LED Matrix CLK | GPIO 18 |
| LED Matrix CS | GPIO 5 |
| Ultrasonic TRIG | GPIO 4 |
| Ultrasonic ECHO | GPIO 2 |
| Touch Button | GPIO 15 |

## States and Behaviors

- **Neutral**: Default state when no interaction is detected
- **Happy**: Triggered when proximity is detected within 30cm
- **Angry**: Triggered when proximity is maintained for too long
- **Sleepy**: Idle state after extended period of inactivity
- **Excited**: Triggered by touch interaction
- **Blinking**: Periodic blinking animation in happy state

## Installation

1. Clone this repository
2. Open the project in Arduino IDE
3. Install required libraries:
   - MD_MAX72XX
   - LedControl
4. Upload the sketch to your ESP32 board
5. Connect the hardware components according to the pin diagram

## Usage

After uploading the code and connecting the hardware:

1. Power on the ESP32
2. The LED matrix will display a neutral face
3. Move your hand close to the ultrasonic sensor to trigger happy expression
4. Touch the button to see the excited expression
5. The face will automatically transition between states based on sensor inputs

## Customization

You can modify the facial expressions by editing the byte arrays in the code. Each expression is defined as an 8x8 bitmap pattern.

## License

This project is open source and available under the MIT License.

## Author

**Youssef** - Created as an interactive electronics project demonstrating sensor integration and LED matrix control with ESP32. 