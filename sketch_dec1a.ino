constexpr int TEMP_SENS_PIN { A0 };
constexpr int POT_PIN { A3 };
constexpr int BTN_RST { 2 }; 
constexpr int BTN_STARTSTOP { 3 };
constexpr int GRN_LED { 6 };
constexpr int RED_LED { 7 };
constexpr int TOLERANCE { 210 };

long lastCheckA = 0;
long lastCheckB = 0;
bool ding = false;

void buttonStartStopPress() {
  long curTime = millis();
  if (curTime - lastCheckA > TOLERANCE) {
    lastCheckA = curTime;
    Serial.println(ding ? "ding" : "dong");
    ding = !ding;
  }
}

// ISR for button B (right)
void buttonResetPress() {
  long curTime = millis();
  if (curTime - lastCheckB > TOLERANCE) {
    lastCheckB = curTime;
    Serial.println("kika");
  }
}

void setup() {
  pinMode(TEMP_SENS_PIN, INPUT);
  pinMode(GRN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  Serial.begin(9600);

  pinMode(BTN_RST, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(2), buttonResetPress, RISING);

  pinMode(BTN_STARTSTOP, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(3), buttonStartStopPress, RISING);
}

void loop() {
  noInterrupts();
  float temperature = analogRead(TEMP_SENS_PIN);
  // Serial.println(temperature);

  temperature = (((temperature*5000)/1024)-500)/10;
  Serial.println(temperature);

  digitalWrite(GRN_LED, HIGH);
  digitalWrite(RED_LED, HIGH);
  interrupts();
}
