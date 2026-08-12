// ------------------------------
// ESP32 Key Matrix Scanner - REVERSED
// Drive columns, read rows
// ------------------------------

const int rowPins[7] = {4, 5, 14, 15, 16, 13, 17};
const int colPins[8] = {25, 19, 18, 23, 22, 21, 27, 26};

bool lastState[7][8];

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("Matrix Scanner (Reversed) Ready...");

  // Column pins as OUTPUT
  for (int c = 0; c < 8; c++) {
    pinMode(colPins[c], OUTPUT);
    digitalWrite(colPins[c], LOW);
  }

  // Row pins as INPUT_PULLDOWN
  for (int r = 0; r < 7; r++) {
    pinMode(rowPins[r], INPUT_PULLDOWN);
  }
}

void loop() {
  for (int c = 0; c < 8; c++) {

    // Activate one column at a time
    digitalWrite(colPins[c], HIGH);
    delayMicroseconds(200);

    for (int r = 0; r < 7; r++) {
      int val = digitalRead(rowPins[r]);

      if (val == HIGH && lastState[r][c] == false) {
        Serial.print("Pressed → Row ");
        Serial.print(r);
        Serial.print("  Col ");
        Serial.println(c);
        lastState[r][c] = true;
      }

      if (val == LOW && lastState[r][c] == true) {
        Serial.print("Released → Row ");
        Serial.print(r);
        Serial.print("  Col ");
        Serial.println(c);
        lastState[r][c] = false;
      }
    }

    digitalWrite(colPins[c], LOW);
  }
}
