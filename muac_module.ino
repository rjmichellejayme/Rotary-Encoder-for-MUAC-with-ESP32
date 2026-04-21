// ------ PIN ASSIGNMENTS ------
#define CLK 22
#define DT  23
#define SW  21

// Rotary encoder variables
long encoderCount = 0;
int lastStateCLK;
int currentStateCLK;

// Smoothing parameters
float smoothedMUAC = 0.0;
float alpha = 0.3; // smoothing factor 0–1 (higher = faster but noisier)

void setup() {
  Serial.begin(115200);

  pinMode(CLK, INPUT);
  pinMode(DT, INPUT);
  pinMode(SW, INPUT_PULLUP);

  lastStateCLK = digitalRead(CLK);

  Serial.println("MUAC Rotary Encoder – Step 2 Running");
}

void loop() {

  // -------- ROTARY ENCODER HANDLING --------
  currentStateCLK = digitalRead(CLK);

  if (currentStateCLK != lastStateCLK) {

    // Rotation direction
    if (digitalRead(DT) != currentStateCLK) {
      encoderCount++;   // clockwise → tightening tape → MUAC increases
    } else {
      encoderCount--;   // counterclockwise → loosening tape
    }

    // Limit encoder count (avoid negative MUAC)
    if (encoderCount < 0) encoderCount = 0;

    // ---- Convert to MUAC in cm ----
    // For now: 1 encoder step = 0.1 cm (1 mm)
    float rawMUAC = encoderCount * 0.1;

    // ---- Smoothing filter ----
    smoothedMUAC = (alpha * rawMUAC) + ((1 - alpha) * smoothedMUAC);

    // ---- Print value ----
    Serial.print("MUAC: ");
    Serial.print(smoothedMUAC, 1);  // 1 decimal place
    Serial.println(" cm");
  }

  lastStateCLK = currentStateCLK;


  // -------- BUTTON PRESS (OPTIONAL) --------
  if (digitalRead(SW) == LOW) {
    static unsigned long lastBtn = 0;
    if (millis() - lastBtn > 300) {
      Serial.println("Button Pressed! (future use: tare/reset)");
    }
    lastBtn = millis();
  }
}
