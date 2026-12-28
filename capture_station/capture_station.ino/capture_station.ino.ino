// Blink an LED on pin 9

const int LED_PIN = 9;  
const int BUTTON_PIN = 2;       // button between pin 2 and ground

int lastState = HIGH;           // last reading; starts "not pressed"

void setup() {                    
  pinMode(LED_PIN, OUTPUT);            // pin 9 is an output: the board drives it HIGH or LOW
  pinMode(BUTTON_PIN, INPUT_PULLUP);   // internal pull-up: HIGH when released, LOW when pressed
  Serial.begin(115200);                // start Serial at 115200 bits per second
  Serial.println("Stage 2 ready: press the button");
}

void loop() {                 
  int state = digitalRead(BUTTON_PIN);    // read pin 2
  
  if (state == LOW) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }

  if (state != lastState) {              // print only when it changes
    if (state == LOW) {
      Serial.println("pressed");
    } else {
      Serial.println("released");
    }
    lastState = state;
  }

  delay(10);       // a short pause hides contact bounce
}