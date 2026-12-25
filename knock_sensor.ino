// Knock sensor and buzzer using a single piezo element
// The piezo on A0 works as a sensor (INPUT) and as a buzzer (OUTPUT)

const int PIEZO = A0;
const int LED = 13;          // built-in "L" LED on the board
const int THRESHOLD = 10;    // detection threshold: tune it using the graph

int peak = 0;                // highest value over the last 30 ms
unsigned long lastPrint = 0; // time of the last point on the graph

void plot(int value) {       // plot the signal and the threshold line
  Serial.print("Signal:");
  Serial.print(value);
  Serial.print(",Threshold:");
  Serial.println(THRESHOLD);
}

void setup() {
  Serial.begin(115200);
  analogReference(INTERNAL); // more sensitive: 0-1.1 V scale instead of 0-5 V
  pinMode(LED, OUTPUT);
}

void loop() {
  int v = analogRead(PIEZO);
  if (v > peak) peak = v;    // remember the maximum

  if (millis() - lastPrint >= 30) { // one point on the graph every 30 ms
    plot(peak);
    peak = 0;
    lastPrint = millis();
  }

  if (v > THRESHOLD) {       // knock detected = sensor
    digitalWrite(LED, HIGH);
    for (int i = 0; i < 10; i++) { // hold the peak on the graph for ~0.3 s
      plot(v);
      delay(30);
    }
    pinMode(PIEZO, OUTPUT);  // the same pin becomes an output = actuator
    tone(PIEZO, 2048, 150);  // 2048 Hz - the loudest frequency of the piezo
    delay(180);
    tone(PIEZO, 2048, 150);  // "beep-beep" in response
    delay(200);
    pinMode(PIEZO, INPUT);   // listen again
    digitalWrite(LED, LOW);

    // wait until the piezo settles: 0.3 s of silence in a row
    unsigned long quietStart = millis();
    while (millis() - quietStart < 300) {
      if (analogRead(PIEZO) > THRESHOLD) {
        quietStart = millis(); // still vibrating - start waiting again
      }
    }
    peak = 0;
    lastPrint = millis();
  }
}
