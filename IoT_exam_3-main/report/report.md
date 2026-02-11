# 1. Introduction
## Project Overview
This Project aims to realize an IoT system monitoring the rainwater level of a tank. This system is composed of 4 subsystems:
## System Scope
- **TMS:** *Tank Monitoring Subsystem* Deployed on an **ESP32** microcontroller,
	this unit captures real-time water levels using a sonar sensor. It interacts with the *Control Unit Subsystem* via the MQTT protocol.
- **CUS:** *Control Unit Subsystem* which is run on a PC and represents the backend of the project
	This subsystem interacts with the *Tank Monitoring Subsystem* via MQTT; with the *Water Channel Subsystem* via the serial line; with the *Dashboard Subsystem* through HTTP/WebSockets
- **WCS:** *Water Channel Subsystem* which is based on Arduino, this subsystem manages the physical water release.
	This subsystem interacts with the *Control Unit Subsystem* through the Serial line
- **DBS:** *Dashboard Subsystem* which is the frontend/web app, potentially running on any device connected to internet
	This subsystem interacts with The *Control Unit Subsystem* through HTTP/WebSockets
## Key Features
- **Dual Operating Modes:** Supports **Automatic Mode** for autonomous logic-based regulation and **Manual Mode** for direct user intervention.
- **Safety Logic:** Automated detection of critical water levels with an emergency release protocol to prevent overflow.
- **Edge Concurrency:** Implementation of **FreeRTOS** on the microcontroller level to ensure responsive, multi-threaded task management. 

# 2. System Architecture

## High-Level Diagram
The following diagram illustrates the data flow and communication protocols between the four subsystems.
![[Untitled Diagram.drawio.png]]

## Technology Stack

| Device  |     Hardware     |               Software/Protocols                |
| :-----: | :--------------: | :---------------------------------------------: |
| **TMS** |      ESP32       |               FreeRTOS, MQTT, C++               |
| **CUS** |        PC        | Python, HTTP(request), <br>MQTT(Paho), PySerial |
| **WCS** |     Arduino      |                   C++, Serial                   |
| **DBS** | PC/Mobile device |                    Node-Red                     |

# 3 Hardware Design (Schematics)

![[Screenshot 2026-01-31 025831.png]]

**Pins used:**
- 12: PushButton
- ~11: Servo
- A0: Potentiometer
- A4: LCD SDA
- A5: LCD SCL

![[Screenshot 2026-01-31 025922.png]]

**Pins used:**
- 40: Sonar Echo
- 41: Sonar Trig
- 13: Led Green
- 14 Led Red
# 4. Software Design and Implementation

## 4.1 Tank Monitoring System (TMS)

### Task Architecture
The ESP32 utilizes **FreeRTOS** to achieve true concurrency via task pinning. The system is split into two primary tasks:
- **`waterUpdateCode`:** Dedicated to high-priority sensor polling and data processing. It is pinned to a specific core to ensure consistent sampling intervals.

- **`connectionUpdateCode`:** Manages the network stack, specifically monitoring the MQTT client state and executing reconnection logic without blocking the sensor readings.

### Finite State Machine
To manage system behavior, a three-state FSM was implemented:
- **WaterLevelState:** Interfaces with the ultrasonic sensor to calculate distance and updates the global `stateManagerESP`.
- **ConnectedState:** This state's main responsibility is to publish the data taken from WaterLevelState to a specific topic on the MQTT Server.
- **ReconnectState:** This state's main responsibility is to check if the ESP32 is connected to the MQTT Server, if not it's job becomes to reconnect it to the Server
![[Screenshot 2026-01-31 030008.png]]
## 4.2 Water Channel Subsystem (WCS)

### Task Architecture
Since the Arduino used does not have an operating system, concurrency was achieved using a **time-triggered cooperative scheduling** approach based on millis().
The main loop() functions as a non-blocking scheduler that completes different tasks, such as: polling the button state to potentially cause a state change, checking if the Serial line has new messages from the CUS using `Serial.available()`  
### FSM Architecture 
The WCS operates in three distinct modes:

- **Automatic:** Servo position is controlled by logic commands received from the CUS.
- **Manual:** Local control is enabled via the potentiometer and physical button.
- **Not Available (Failsafe):** Triggered if communication with the CUS is lost for a predefined timeout, ensuring the system defaults to a safe state.

![[Screenshot 2026-01-31 030107.png]]
### Servo implementation
Seeing as a Servo was to be used I implemented the map function to help with coherent communications between devices, first from the Servo to the motor, changing the 0-1023 range down to a 0-90, and once again from the servo degrees to the **DBS**, so that I would be able to display how open the Servo was at a given moment in percentage, in other words going from 0-90 to 0-100

## 4.3 Control unit Subsystem

The CUS processes incoming data using a conditional priority-based algorithm. Rather than using intensive threading for checks, the logic is **event-driven**, triggering only upon receiving a new MQTT message:

1. **Critical Threshold:** If water exceeds the absolute maximum, the valve opens to $100\%$ immediately.
2. **Warning Threshold (Temporal Logic):** If water exceeds a warning limit, the CUS records a timestamp (Epoch time). If the level remains high for a sustained duration, the valve opens to $50\%$. This prevents "jitter" or unnecessary opening due to minor ripples in the tank.
3. **Connectivity Watchdog:** A timer monitors the "Last Will and Testament" or message frequency from the TMS; if the gap exceeds a threshold, the system enters an "Unconnected" error state

## 4.4 Dashboard Subsystem
### UI Layout
![[Screenshot 2026-01-31 030140.png]]

### Functionality
The **DBS** uses different protocols to display information: HTTP is used to communicate with the CUS, the dashboard acts as an HTTP server. The CUS pushes updates to the Dashboard via HTTP POST requests whenever the state changes. 

# 5 Communications Protocols
* **MQTT (TMS - CUS)**
	- Communications through Topics (e.g., esp32/motor_update, esp32/sonar_sensor)
	- Payload containing String (e.g., "esp32/state_change_update Entered_Automatic_State", "56")
- **Serial (WCS - CUS)**
	- Message format (e.g., "C", "56")
	- Baud rate used
- **HTTP API (DBS - CUS)**
	- Method: `Post`
	- Endpoint: `/update-tank`
	- Payload: JSON object containing the relevant information to be sent to the Dashboard

# 6 Testing and Behaviour
- **Automatic Mode Test:** If The water level inside the Tank were to rise above the max water value then the Servo motor will open completely; if, on the other hand, the water level were to rise above the warning water limit for a given amount of time, then the Servo would open only half way
- **Manual Mode Test:** If the physical pushbutton were to be pressed the mode would switch from either Automatic to Manual or vice versa. When in manual mode it is possible to control the openness of the servo by either rotating the physical potentiometer or by interacting with the widget found in the **DBS**

# 7 Videos

By clicking [this link](https://liveunibo-my.sharepoint.com/:v:/g/personal/kelly_applebee_studio_unibo_it/IQBVR80vWaHwSoUIn7ip1qAKAfzwaTB-ojTUMJbv-Quo2Dw?nav=eyJyZWZlcnJhbEluZm8iOnsicmVmZXJyYWxBcHAiOiJPbmVEcml2ZUZvckJ1c2luZXNzIiwicmVmZXJyYWxBcHBQbGF0Zm9ybSI6IldlYiIsInJlZmVycmFsTW9kZSI6InZpZXciLCJyZWZlcnJhbFZpZXciOiJNeUZpbGVzTGlua0NvcHkifX0&e=7M7tp8) you will be redirected to the OneDrive page to View the video regarding the General functionality of the project; [this link](LCD_Sensor_functionality.mp4](https://liveunibo-my.sharepoint.com/:v:/g/personal/kelly_applebee_studio_unibo_it/IQATh8jMnyJfSZuMZp9LyQScAUixgTwQwl3riCYuLUYjFsc?nav=eyJyZWZlcnJhbEluZm8iOnsicmVmZXJyYWxBcHAiOiJPbmVEcml2ZUZvckJ1c2luZXNzIiwicmVmZXJyYWxBcHBQbGF0Zm9ybSI6IldlYiIsInJlZmVycmFsTW9kZSI6InZpZXciLCJyZWZlcnJhbFZpZXciOiJNeUZpbGVzTGlua0NvcHkifX0&e=MgPBIj) shows the lcd working with the Sonar Sensor; whilst [this final link]([LCD_Manual_State.mp4](https://liveunibo-my.sharepoint.com/:v:/g/personal/kelly_applebee_studio_unibo_it/IQDIimCSD4G0SKna2eDl9PvZAZwrZbg5Z7WLQIbn1N0qgE8?nav=eyJyZWZlcnJhbEluZm8iOnsicmVmZXJyYWxBcHAiOiJPbmVEcml2ZUZvckJ1c2luZXNzIiwicmVmZXJyYWxBcHBQbGF0Zm9ybSI6IldlYiIsInJlZmVycmFsTW9kZSI6InZpZXciLCJyZWZlcnJhbFZpZXciOiJNeUZpbGVzTGlua0NvcHkifX0&e=wvyROO) shows the LCD working while in manual state.