ESP32-CAM Smart Motion Detection Camera

Rajan Robotics – Vision to Reality

Project Overview

This project demonstrates an automatic image capture system using ESP32-CAM and an HC-SR501 PIR motion sensor.

When the PIR sensor detects movement, the ESP32-CAM captures a JPEG photograph and stores it on a microSD card.

The ESP32-CAM also creates its own Wi-Fi access point and hosts a web dashboard. Users can connect through a smartphone or computer to check the motion detection status and view the latest captured image.

No internet connection or separate mobile application is required.

Features

- PIR-based motion detection
- Automatic image capture
- JPEG image storage
- microSD card support
- Latest image viewing through browser
- Wi-Fi access point
- Smartphone-friendly web dashboard
- Onboard flash LED motion indication
- Motion cooldown to avoid repeated captures
- No internet connection required

Hardware Requirements

Component| Quantity
ESP32-CAM AI Thinker| 1
OV2640 Camera| 1
HC-SR501 PIR Sensor| 1
microSD Card| 1
FTDI USB-to-TTL Programmer| 1
Regulated 5V Supply| 1
Jumper Wires| As required

Pin Connections

Component| ESP32-CAM
PIR OUT| GPIO 13
PIR VCC| 5V (if supported)
PIR GND| GND
Onboard Flash LED| GPIO 4

The microSD card operates in 1-bit mode.

microSD Interface

In 1-bit mode, the SD_MMC interface uses:

- GPIO 14 – CLK
- GPIO 15 – CMD
- GPIO 2 – D0

GPIO13 is therefore available for the PIR sensor.

FTDI Programming Connections

FTDI| ESP32-CAM
TX| U0R (GPIO3)
RX| U0T (GPIO1)
GND| GND
5V| 5V

For uploading, connect GPIO0 to GND. After uploading, disconnect GPIO0 from GND and press RESET.

Software Requirements

- Arduino IDE
- ESP32 board package
- ESP32-CAM AI Thinker board selection

The camera, Wi-Fi and microSD functions use libraries included with the ESP32 Arduino board package. No separate PIR library is required.

Wi-Fi Configuration

The ESP32-CAM creates its own Wi-Fi access point.

Parameter| Value
SSID| Rajan_Robotics
Password| RR123456
Dashboard| http://192.168.4.1
Latest Image| http://192.168.4.1/latest

How to Use

1. Insert a FAT32-formatted microSD card into the ESP32-CAM.
2. Connect the HC-SR501 PIR sensor to GPIO13.
3. Upload the Arduino sketch using the AI Thinker ESP32-CAM board selection.
4. Disconnect GPIO0 from GND after uploading.
5. Press RESET.
6. Allow the PIR sensor to warm up and stabilize.
7. Connect your smartphone to the Rajan_Robotics Wi-Fi network.
8. Enter password RR123456.
9. Open http://192.168.4.1 in a browser.
10. Move in front of the PIR sensor.
11. Check the dashboard and latest captured image.
12. Remove the microSD card safely after powering down to inspect stored photographs.

Working Principle

1. The HC-SR501 PIR sensor detects changes in infrared radiation caused by movement.
2. The sensor sends a digital signal to GPIO13.
3. ESP32-CAM detects the motion event.
4. The OV2640 camera captures a JPEG image.
5. The image is stored on the microSD card with a unique filename.
6. The onboard flash LED indicates motion detection.
7. The Wi-Fi dashboard displays the latest motion status and photograph.

Applications

- Educational security camera prototypes
- Motion-triggered photography
- Workshop monitoring demonstrations
- Embedded camera projects
- IoT learning systems
- Remote visual monitoring in controlled environments

Learning Outcomes

- ESP32-CAM interfacing
- PIR motion sensor interfacing
- Digital input programming
- JPEG image capture
- microSD card file handling
- Wi-Fi access point configuration
- HTTP web server development
- Event-based embedded programming

Troubleshooting

Camera initialization failed

- Check the OV2640 camera ribbon cable.
- Confirm AI Thinker ESP32-CAM board selection.
- Check the regulated 5V supply.

PIR sensor does not detect movement

- Check VCC, GND and OUT connections.
- Allow the sensor to warm up.
- Adjust its sensitivity and delay potentiometers.
- Verify its output signal polarity.

microSD card not detected

- Format the card as FAT32.
- Use a compatible microSD card.
- Check that the card is inserted properly.
- Confirm SD_MMC is initialized in 1-bit mode.

ESP32-CAM keeps restarting

- Use a stable regulated 5V supply.
- Check power connections.
- Reduce camera frame size if necessary.

Security and Privacy

- Change the default Wi-Fi password before deployment.
- Use the camera only where recording is permitted.
- Inform people when camera monitoring is active.
- Do not expose the camera dashboard directly to the public internet.
- This is an educational prototype, not a certified security system.

Project Information

Project Number: 20
Project Name: ESP32-CAM Smart Motion Detection Camera
Controller: ESP32-CAM AI Thinker
Camera: OV2640
Sensor: HC-SR501 PIR
Storage: microSD Card
Organisation: Rajan Robotics
Tagline: Vision to Reality
Registration: UDYAM-TN-27-0023934

License

This project is provided for educational and demonstration purposes. You may adapt it for learning and non-commercial projects with appropriate attribution.

---
![ESP32-CAM Smart Motion Detection Camera - Rajan Robotics](ESP32_CAM_Smart_Motion_Detection.png)
---

Rajan Robotics – Vision to Reality
