# Control-Bulb-with-a-Switch-Using-IoT-Cloud

## About
A cloud-integrated smart switch system that lets you control a light bulb 
remotely from any internet-connected device in real time.

## Components Used
- ESP8266 Wi-Fi Module
- Relay Module
- Light Bulb
- Arduino / NodeMCU
- Jumper wires, breadboard

## How It Works
1. ESP8266 connects to Wi-Fi and links to an IoT cloud platform
2. User sends ON/OFF command from web dashboard or mobile
3. Cloud relays the command to the ESP8266 via MQTT protocol
4. ESP8266 triggers the relay to switch the bulb on or off

## Results
- Achieved under 2-second response time for remote commands
- Includes energy usage logging for power consumption tracking

## Tools
- Arduino IDE
- MQTT Protocol
- IoT Cloud Platform (e.g., Blynk / Arduino Cloud)
- C/C++
