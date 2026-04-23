const int buttonPin = 2;

volatile unsigned long lastTime = 0;
volatile unsigned long currentTime = 0;
volatile unsigned long interval = 0;
volatile bool newData = false;

void IRAM_ATTR handleInterrupt() {
  currentTime = micros();
  interval = currentTime - lastTime;
  lastTime = currentTime;
  newData = true;
}

void setup() {
  Serial.begin(115200);

  pinMode(buttonPin, INPUT_PULLDOWN);

  attachInterrupt(digitalPinToInterrupt(buttonPin), handleInterrupt, RISING);
}

void loop() {

  if (newData) {

    noInterrupts();
    unsigned long localInterval = interval;
    newData = false;
    interrupts();

    Serial.print("Tiempo entre pulsos: ");
    Serial.print(localInterval);
    Serial.println(" us");

    float freq = 1000000.0 / localInterval;

    Serial.print("Frecuencia estimada: ");
    Serial.print(freq);
    Serial.println(" Hz");
  }
}