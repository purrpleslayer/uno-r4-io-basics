// Blink an LED on pin 9

const int LED_PIN = 9;  
const int BUTTON_PIN = 2;       // button between pin 2 and ground
const int LDR_PIN = A0;         // middle of the light-sensor divider

int lastState = HIGH;           // last reading; starts "not pressed"
unsigned long lastPrint = 0;    // when last printed the light level

void setup() {                    
  pinMode(LED_PIN, OUTPUT);            // pin 9 is an output: the board drives it HIGH or LOW
  pinMode(BUTTON_PIN, INPUT_PULLUP);   // internal pull-up: HIGH when released, LOW when pressed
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

  // --- Light level (stage 3), every 200 ms ---
  if (millis() - lastPrint >= 200) {   // millis() = milliseconds since power-on
    lastPrint = millis();              // no delay(), so the button stays responsive
    int raw = analogRead(LDR_PIN);     // ADC: 0 (0 V) to 1023 (5 V)
    float volts = raw * 5.0 / 1023.0;  // convert back to volts
    Serial.print("light raw=");
    Serial.print(raw);
    Serial.print("  volts=");
    Serial.println(volts, 2);          // 2 decimal places
  }

  delay(10);       // a short pause hides contact bounce
}