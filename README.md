# Parking Slot System Using Ultrasonic Sensor HY-SRF05 and SERVO SG90

## Project Description

The **Parking Slot System** is an Arduino-based project designed to monitor and display the availability of parking spaces automatically. This system uses two HY-SRF05 ultrasonic sensors to detect vehicles entering and leaving the parking area, an Arduino UNO as the main controller, an SG90 servo motor to control the parking gate, and an I2C LCD 16x2 to display the number of available parking slots. The system is designed with a total capacity of four parking spaces. When a vehicle enters the parking area, the ultrasonic sensor detects its presence, the servo motor automatically opens the gate, and the number of available parking slots decreases by one. Conversely, when a vehicle exits, the system detects its presence and increases the available parking count. If all parking spaces are occupied, the LCD displays a "Parking Full" notification to inform users that no spaces are available. This project aims to provide a simple and efficient solution for monitoring parking availability and improving parking management through an automated system.

## Components Used
| No. | Component | Quantity |
|---|---|---|
| 1 | Arduino UNO | 1 unit |
| 2 | HY-SRF05 Ultrasonic Sensor | 2 units |
| 3 | I2C LCD 16x2 | 1 unit |
| 4 | SG90 Servo Motor (180 Degrees) | 1 unit |
| 5 | Breadboard | 1 unit |
| 6 | Male-to-Male Jumper Wires | 3 sets |
| 7 | USB Printer Cable | 1 unit |
| 8 | Black Cardboard | 1 piece |

## How It Works
1. The entrance ultrasonic sensor detects an incoming vehicle.
2. The Arduino checks the availability of parking spaces.
3. If a parking space is available, the servo motor opens the gate and the available slot count decreases.
4. The exit ultrasonic sensor detects an outgoing vehicle.
5. The available slot count increases when a vehicle exits.
6. The LCD displays the current number of available parking spaces.
7. When all parking spaces are occupied, the LCD displays "SORRY :( Parking Full".
