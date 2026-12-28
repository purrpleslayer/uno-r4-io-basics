// Blink an LED on pin 9

const int LED_PIN = 9;  
const int BUTTON_PIN = 2;       // button between pin 2 and ground
const int LDR_PIN = A0;         // middle of the light-sensor divider
const int PASS_PIN = 6;         // the transistor's base, through 1 kOhm

int lastState = HIGH;           // last reading; starts "not pressed"
unsigned long lastPrint = 0;    // when last printed the light level

void setup() {                    
  pinMode(LED_PIN, OUTPUT);            // pin 9 is an output: the board drives it HIGH or LOW
  pinMode(BUTTON_PIN, INPUT_PULLUP);   // internal pull-up: HIGH when released, LOW when pressed
  pinMode(PASS_PIN, OUTPUT);
  digitalWrite(PASS_PIN, LOW);       // base LOW: transistor off, pass lamp off
  Serial.begin(115200);                // start Serial at 115200 bits per second
  Serial.println("Stage 3 ready: press the button, cover the sensor, shine a torch");
}

void loop() {  
  // --- Button and LED ---               
  int state = digitalRead(BUTTON_PIN);
  digitalWrite(LED_PIN, state == LOW ? HIGH : LOW);  // pressed = LED on    
  if (state != lastState) {            
    Serial.println(state == LOW ? "pressed" : "released");
    lastState = state;
  }

  // --- Light level, once a second ---
  if (millis() - lastPrint >= 1000) {   // millis() = milliseconds since power-on
    lastPrint = millis();              // no delay(), so the button stays responsive
    Serial.print("light raw=");
    Serial.println(analogRead(LDR_PIN));
  }

  // --- Commands from the laptop ---
  if (Serial.available() > 0) {
    String cmd = Serial.readStringUntil('\n');  // read up to the Enter key
    cmd.trim();                                 // remove spaces and stray '\r'
    if (cmd == "pass") {
      digitalWrite(PASS_PIN, HIGH);   // base HIGH: transistor on, loop complete, lamp lights
      Serial.println("OK pass lamp on");
      delay(500);                     // keep it lit for half a second
      digitalWrite(PASS_PIN, LOW);    // base LOW: transistor off, lamp off
    } else {
      Serial.print("ERR unknown command: ");
      Serial.println(cmd);
    }
  }

  delay(10);       // a short pause hides contact bounce
}