# Parking Slot System Using Arduino UNO

## Project Description

The **Parking Slot System** is an Arduino-based project designed to monitor and display the availability of parking spaces automatically. This system uses two HY-SRF05 ultrasonic sensors to detect vehicles entering and leaving the parking area, an Arduino UNO as the main controller, an SG90 servo motor to control the parking gate, and an I2C LCD 16x2 to display the number of available parking slots. The system is designed with a total capacity of four parking spaces. When a vehicle enters the parking area, the ultrasonic sensor detects its presence, the servo motor automatically opens the gate, and the number of available parking slots decreases by one. Conversely, when a vehicle exits, the system detects its presence and increases the available parking count. If all parking spaces are occupied, the LCD displays a "Parking Full" notification to inform users that no spaces are available. This project aims to provide a simple and efficient solution for monitoring parking availability and improving parking management through an automated system.
## Components Used

The following components are used in this project:

- Arduino UNO
- 2x HY-SRF05 Ultrasonic Sensors
- SG90 Servo Motor
- I2C LCD 16x2
- Breadboard
- Jumper Wires
- USB Cable
- Miniature Cars (for testing)

## How It Works

1. The entrance ultrasonic sensor detects an incoming vehicle.
2. The Arduino checks the availability of parking spaces.
3. If a parking space is available, the servo motor opens the gate and the available slot count decreases.
4. The exit ultrasonic sensor detects an outgoing vehicle.
5. The available slot count increases when a vehicle exits.
6. The LCD displays the current number of available parking spaces.
7. When all parking spaces are occupied, the LCD displays "Parking Full".
