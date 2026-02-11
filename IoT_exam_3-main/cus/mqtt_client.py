import time
import paho.mqtt.client as paho     # for mqtt
from paho import mqtt
import serial                       # For Arduino
import requests                     # For HTTP
import threading                    # Added for non-blocking HTTP

# CONFIGURATION 
NODE_RED_URL = "http://localhost:1880/update-tank"
SERIAL_PORT = "COM7"
MQTT_BROKER = "7d5d1b5d71624111bc4ab062aed42ba9.s1.eu.hivemq.cloud"
MQTT_PORT = 8883
MQTT_USER = "kelly"
MQTT_PASS = "TestTest1"

# Global Variables
currentState = "WAITING..."  # Default state
previous_state = currentState
last_http_time = 0
last_mqtt_msg_time = 0
initial_water_time = 0
max_water_value = 10
warning_water_value = 20
max_time_for_warning = 6
lastSentCommand = ""

# Serial Setup
try:
    ser = serial.Serial(SERIAL_PORT, 9600, timeout=0.1)
    ser.flushInput()
    print(f"Connected to Serial: {ser.name}")
    time.sleep(2)               # Arduino setup if necessary
except Exception as e:
    print(f"FATAL: Could not connect to Serial: {e}")
    exit()

# HTTP Thread
# Created a Thread in order to not block Serial from reading
def send_heartbeat_thread():
    # Has to be a dictionary for Node-Red to function correctly
    payload = {
        "system_state": currentState
    }
    try:
        requests.post(NODE_RED_URL, json=payload, timeout=1.0)  # Send message through HTTP
    except Exception as e:
        print(f"HTTP Heartbeat Failed: {e}")
        
def checkWaterLimit(water_value):
    
    # There is a check to see if the last command was the same that is about to be sent to make sure we don't send unnecessary commands
    
    global initial_water_time, max_time_for_warning, lastSentCommand
    
    # if the water level is less than the maximum and the last command is not F
    if (water_value < max_water_value) and lastSentCommand != "F":
        # F for full to keep in line with Sending only 1 char over the Serial line
        print("Sent F ")
        ser.flush()
        ser.write(b"F")
        ser.flush()
        initial_water_time = 0
        lastSentCommand = "F"
        # Set the last sent command to F for checks further on
    else:
        # if initial_water_time hasn't been initialised
        if (initial_water_time == 0):
            initial_water_time = time.time()    # initilise them
        elif (
            water_value < warning_water_value # if the water value is less than the warning
            and time.time() - initial_water_time >= max_time_for_warning    # enough time has passed
            and lastSentCommand != "H"  # and the last command is not half
            ):
                # H for Half to keep in line with Sending only 1 char over the Serial line
                print("H")
                ser.write(b"H")
                ser.flush()
                initial_water_time = 0
                lastSentCommand = "H"
        # if everything else is false and the last command was not C send a new C command
        elif lastSentCommand != "C" and water_value > warning_water_value:
            print("C")
            ser.flush()
            ser.write(b"C")
            lastSentCommand = "C"

# MQTT Callbacks 
def on_connect(client, userdata, flags, rc, properties=None):
    print("Connected to HiveMQ (RC: %s)" % rc)                  # Debug 
    client.subscribe("esp32/+")                                 # Subscribe to all esp32/*/ topics, these are the only ones necessary for now and I need to know everything that goes on in these topics
    ser.write(b"R")                                             # Comunicate to Arduino that we Reconnected

def on_message(client, userdata, msg):
    global currentState, last_mqtt_msg_time, previous_state     # Variables used throughout the code but updated here
    
    last_mqtt_msg_time = time.time()                            # Everytime a message is received restart the timer
    try:
        decoded = msg.payload.decode("utf-8")                   # Payload in plain text
                                                                # For future: encode messages
        if msg.topic in ["esp32/state_change", "esp32/state_change_update"]: # if we update the state 
            # State change is messsage from Dashboard, udpate is from rest will change after exam if needed for better clarity
            currentState = decoded
            previous_state = currentState
            print(f"State Updated: {currentState}")                             # In this case the decoded message is just the Current State
            ser.write(msg.payload)                                              # Send to Arduino to change State 

        elif msg.topic == "esp32/motor_command":
            print(f"Message that has been sent => {msg.payload}")
            ser.write(msg.payload)                                      # Send to Arduino for usage in Manual Mode

        elif msg.topic == "esp32/sonar_sensor":
            print(f"Sensor Data: {decoded}")
            checkWaterLimit(float(decoded)) # water check logic

    except Exception as e:
        print(f"Message Error: {e}")

# End of MQTT Callbacks 


# Main
client = paho.Client(client_id="PythonGateway", protocol=paho.MQTTv5)
client.on_connect = on_connect
client.on_message = on_message
client.tls_set(tls_version=mqtt.client.ssl.PROTOCOL_TLS)
client.username_pw_set(MQTT_USER, MQTT_PASS)

# Last will command
client.will_set("esp32/state_change_update", payload="NOT AVAILABLE", qos=0, retain=True)

client.connect(MQTT_BROKER, MQTT_PORT, keepalive=30)
client.loop_start()
 
print("Gateway Running...")

try:
    while True:
        current_time = time.time()
        
        if (last_mqtt_msg_time == 0):
            last_mqtt_msg_time = time.time()

        elif (time.time() - last_mqtt_msg_time > 10):
            # print("Time Difference => ", time.time() - last_mqtt_msg_time)
            currentState = "UNCONNECTED"

        else:
            currentState = previous_state
            if ser.in_waiting > 0:
                try:
                    line = ser.readline().decode('utf-8').strip()
                    parts = line.split()
                    
                    # Message format to be received "topic message"
                    if len(parts) >= 2:
                        topic = parts[0]
                        message = parts[1].replace("_", " ")
                        print(f"Arduino -> MQTT: {topic} : {message}")
                        client.publish(topic, message)
                except Exception as e:
                    print(f"Serial Read Error: {e}")

        # SEND HTTP 
        if (current_time - last_http_time) >= 2:
            # Run in a thread so we don't pause the loop
            t = threading.Thread(target=send_heartbeat_thread)
            t.start()
            last_http_time = current_time

        # Small sleep to save CPU
        time.sleep(0.01)

except KeyboardInterrupt:
    print("Stopping...")
    client.loop_stop()
    ser.write(b"D") # we are disconnecting
    ser.close()