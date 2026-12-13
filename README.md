Semester assignment
Study Desk Comfort Monitor
Concept

A small box for a student's desk that checks whether the room is too warm, too humid or too dark to study well. A DHT11 measures temperature and humidity, and a light sensor (LDR) measures how bright the desk is. An LED on the box lights up when the room gets too warm. The Arduino sends everything over USB to Node-RED, whose dashboard shows live values, a history chart and statistics, and pops up a warning ("Too warm to study") when the temperature crosses the limit. The student sees at a glance whether the room is helping or hurting their focus, instead of reading raw numbers.

Tier

Tier 1

[x] Clear concept (who uses it, why the data matters)
[x] 2 different sensors: DHT11 (temperature + humidity) and LDR (light)
[x] 1 output reacting to sensor data: LED on pin 9 turns on above the temperature limit
[x] Arduino sends data over serial
[x] Node-RED validates and splits messages (regex); malformed messages are ignored
[x] Dashboard: each sensor live, a history chart, gauges
[x] 3 live statistics: min, max, average of the last 20 temperature readings
[x] Threshold alert: popup "Too warm to study" and gauge colour segments
[x] Analog sensor shown raw (0-1023) next to the converted value (%), conversion explained below
[x] Clean, commented Arduino code split into functions (readAndSend, updateOutputs, sendData, beep)
Hardware
Part	Connection
DHT11 module	S to pin 2, + to 5V, - to GND
LDR + 10 kOhm resistor	LDR between 5V and A0, 10 kOhm between A0 and GND (voltage divider)
LED + 220 Ohm resistor	pin 9, then 220 Ohm, then LED long leg; short leg to GND

The sketch also declares a buzzer on pin 8. No buzzer is connected in my build, so it does nothing.

See docs/ for the wiring diagram and photos of the real setup.

Message format (Arduino to Node-RED)

One line every 2 seconds, 9600 baud:

T:22.4;H:43.0;L:228\n
T temperature in degrees C, H humidity in %, L raw light value 0-1023.
Node-RED checks every line with this regex and drops anything that does not match:
^T:(-?\d+(?:\.\d+)?);H:(\d+(?:\.\d+)?);L:(\d{1,4})$

^ and $ force the whole line to match. \d+ means one or more digits, (?:\.\d+)? an optional decimal part, -? an optional minus sign. A light value above 1023 is also rejected, because a 10-bit ADC cannot produce it.

Raw value to converted value

The Arduino's ADC is 10-bit, so it turns 0-5 V into 2^10 = 1024 steps (0-1023).

Light % = raw / 1023 x 100 (for example 639 gives 62 %)
Voltage = raw x 5 / 1023

The dashboard shows "Light raw (0-1023)" next to the "Light" gauge in %.

Live statistics and why they are useful
Min, max and average temperature over the last 20 readings (about 40 seconds). The Node-RED function node keeps the last 20 values in its context and drops the oldest with shift().
The average smooths out the DHT11's small jumps, so the student sees the real trend instead of noise.
Min and max show whether the room is drifting, for example when the sun hits the desk.
The alert fires only when the temperature crosses the limit (28 C), not on every reading, so it does not spam the user.
How to run
Arduino IDE: install the library "DHT sensor library" by Adafruit (Tools > Manage Libraries). Open arduino/comfort_monitor/comfort_monitor.ino, choose Board: Arduino Uno and the port (COM3 on my laptop), and upload.
Close the Arduino Serial Monitor. Only one program can use the COM port at a time.
Node-RED: install the extra nodes listed in node-red/nodes.md:
node-red-node-serialport
@flowfuse/node-red-dashboard
Start Node-RED with node-red, open http://localhost:1880, import node-red/flows.json, set the serial port in the serial node to your COM port, and click Deploy.
Open the dashboard at http://localhost:1880/dashboard.

Process and reflection

The suggested plan was five weeks. I started late and built everything in the last days before the deadline: hardware first, then the Arduino sketch, then Node-RED and the dashboard. Because of this, my commit history is short and all from the last days, and I chose Tier 1 instead of Tier 2 so I could finish a working, explainable project.

Biggest problems and how I solved them.

The Serial Monitor said "Serial port busy". Node-RED was already using COM3. I learned that only one program can use the port, so I close the Serial Monitor before running Node-RED. The Node-RED dashboard refused to deploy. The dashboard page was missing its UI and theme settings, and the group and gauge depended on it. Adding both fixed it.
Wiring errors on the breadboard. I fixed them by checking each wire against the row and column numbers and testing one sensor at a time.
The alert only fires when the temperature crosses the limit, so it looked broken when the room was already above a test limit. I understood this by reading my own code and testing with a lower limit.

What I would do differently. Start in the first week and commit after every small step. Add the buzzer and a second page with settings, so the thresholds could be changed from the dashboard (Tier 2). Add a timestamp to the min and max.

Sources and tools used. Claude (AI assistant by Anthropic) for step-by-step guidance, debugging help and code suggestions, which I typed in, tested and can explain; the Arduino and Node-RED documentation; the Adafruit DHT library.
@flowfuse/node-red-dashboard
Start Node-RED with node-red, open http://localhost:1880, import node-red/flows.json, set the serial port in the serial node to your COM port, and click Deploy.
Open the dashboard at http://localhost:1880/dashboard.
