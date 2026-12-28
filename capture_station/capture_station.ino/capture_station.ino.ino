// Blink an LED on pin 9

const int LED_PIN = 9;          

void setup() {                  // runs once, when the board powers on or resets
  pinMode(LED_PIN, OUTPUT);     // pin 9 is an output: the board drives it HIGH or LOW
  Serial.begin(115200);         // start Serial at 115200 bits per second
  Serial.println("Stage 1 ready");
}

void loop() {                   // runs over and over forever
  digitalWrite(LED_PIN, HIGH);  // pin 9 to 5 V: current flows, LED on
  Serial.println("LED on");
  delay(500);                   // wait half a second

  digitalWrite(LED_PIN, LOW);   // pin 9 to 0 V: no current, LED off
  Serial.println("LED off");
  delay(500);
}