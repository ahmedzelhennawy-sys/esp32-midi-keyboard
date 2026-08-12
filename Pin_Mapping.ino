// -----------------------------------------------------
// ESP32 Key Matrix Scanner - GUIDED ARRAY BUILDER
// This code guides you to press keys in sequential order (Key 1, Key 2, Key 3...)
// and outputs the final, corrected rowPins and colPins arrays for your MIDI app.
// -----------------------------------------------------

// --- Current (Scrambled) Pin Definitions ---
// These are the pins currently being used in your wiring. The code needs these to find the key you press.
const int rowPinsCurrent[7] = {17, 4, 5, 15, 14, 13, 16}; 
const int colPinsCurrent[8] = {27, 26, 25, 19, 18, 23, 22, 21}; 

const int NUM_ROWS = 7;
const int NUM_COLS = 8;
const int TOTAL_KEYS = 54; // Confirmed 54 keys

// --- Data Storage for the Guide ---
// These arrays will store the physical pin numbers in musical order (0-53).
int rowPinSequence[TOTAL_KEYS];
int colPinSequence[TOTAL_KEYS];
int keyIndex = 0; // Current key being recorded
bool isScanningComplete = false;
bool keyWasPressed = false; // Debounce flag

// --- Utility: Print Final Arrays ---
void printFinalArrays() {
  Serial.println("\n\n************************************************************************");
  Serial.println("                  SCAN COMPLETE! FINAL ARRAYS BELOW:                    ");
  Serial.println("************************************************************************\n");

  // 1. DEDUCE AND PRINT FINAL ROW PINS (The first pin of each row/octave defines the row order)
  // We sample the row pin at the start of each group (index 0, 8, 16, 24, 32, 40, 48)
  Serial.print("const int rowPins[NUM_ROWS] = {");
  for (int r = 0; r < NUM_ROWS; r++) {
    // Check if the starting index for this row is within the 54 recorded keys
    if (r * NUM_COLS < TOTAL_KEYS) {
        Serial.print(rowPinSequence[r * NUM_COLS]);
    } else {
        // Stop printing if the row has no recorded keys
        break;
    }
    
    if (r < NUM_ROWS - 1) {
      Serial.print(", ");
    }
  }
  Serial.println("};");

  // 2. DEDUCE AND PRINT FINAL COL PINS (The first 8 pins define the column order)
  // We sample the column pin for the first 8 recorded keys (index 0 through 7)
  Serial.print("const int colPins[NUM_COLS] = {");
  for (int c = 0; c < NUM_COLS; c++) {
    Serial.print(colPinSequence[c]);
    if (c < NUM_COLS - 1) {
      Serial.print(", ");
    }
  }
  Serial.println("};");
  Serial.println("\n************************************************************************\n");
  Serial.println("Copy these two arrays into your MIDI application and re-upload.");
}


void setup() {
  Serial.begin(115200);
  delay(2000);

  // Column pins as OUTPUT
  for (int c = 0; c < NUM_COLS; c++) {
    pinMode(colPinsCurrent[c], OUTPUT);
    digitalWrite(colPinsCurrent[c], LOW);
  }

  // Row pins as INPUT_PULLDOWN
  for (int r = 0; r < NUM_ROWS; r++) {
    pinMode(rowPinsCurrent[r], INPUT_PULLDOWN);
  }
  
  Serial.println("--- Guided Pin Arranger Ready (54 Keys) ---");
  Serial.print("Press Key 1: The lowest note you want on your keyboard.");
}

void loop() {
  if (isScanningComplete) {
    return;
  }

  bool keyFound = false;

  for (int c = 0; c < NUM_COLS; c++) {
    digitalWrite(colPinsCurrent[c], HIGH);
    delayMicroseconds(50); // Shorter delay is fine for this scanner

    for (int r = 0; r < NUM_ROWS; r++) {
      if (digitalRead(rowPinsCurrent[r]) == HIGH) {
        keyFound = true;

        if (keyWasPressed == false) {
          // --- Key Pressed (First detection) ---
          rowPinSequence[keyIndex] = rowPinsCurrent[r];
          colPinSequence[keyIndex] = colPinsCurrent[c];

          Serial.print("\n-> Recorded Pin Pair for Key ");
          Serial.print(keyIndex + 1);
          Serial.print(": Row Pin ");
          Serial.print(rowPinSequence[keyIndex]);
          Serial.print(", Col Pin ");
          Serial.println(colPinSequence[keyIndex]);

          keyIndex++;
          keyWasPressed = true;
          
          if (keyIndex >= TOTAL_KEYS) {
            isScanningComplete = true;
            printFinalArrays();
            break; // Break out of inner loop
          } else {
            // Prompt for the next key
            Serial.print("\nPress Key ");
            Serial.print(keyIndex + 1);
            Serial.println(": The next note in the sequence. (");
            Serial.print(TOTAL_KEYS - keyIndex);
            Serial.println(" remaining)");
          }
        }
      }
    }

    digitalWrite(colPinsCurrent[c], LOW);
    if (isScanningComplete) break;
  }

  // --- Debounce: Key Released ---
  if (!keyFound && keyWasPressed) {
    keyWasPressed = false;
  }
  
  delay(10); // Main loop delay
}