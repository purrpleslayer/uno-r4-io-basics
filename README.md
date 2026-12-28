# Arduino sensor input and load switching
 
A small learning project to get hands-on with embedded basics on an Arduino Uno R4 WiFi: a button, a light sensor, an LED, and a second LED switched through a transistor, with a few commands over Serial.
 
![Breadboard setup](docs/setup.jpg)

## On the breadboard
- Red LED on pin 9, through a 220 Ω resistor. Lights while the button is held.
- Button on pin 2, using the internal pull-up.
- Photoresistor in a voltage divider with a 10 kΩ resistor, read on A0.
- Green LED switched by a PN2222 transistor, driven from pin 6 through 1 kΩ.
 
## Serial interface

At 115200 baud, the board prints pressed / released and the light level once a second. Typing pass turns the green LED on for half a second.
 
![Serial Monitor output](docs/running.jpg)