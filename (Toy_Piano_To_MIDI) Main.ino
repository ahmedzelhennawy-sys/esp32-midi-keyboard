// ESP32 WROOM Matrix Scanner for Hairless MIDI Bridge (115200 Baud)
// FINAL WORKING VERSION: Piano-order Note Mapping (Row × Col = 56 keys)

// ------------------------------------------------------------------

// == PIN DEFINITIONS ==
const int rowPins[7] = {4, 5, 14, 15, 16, 13, 17};      // 7 rows (inputs)
const int colPins[8] = {25, 19, 18, 23, 22, 21, 27, 26}; // 8 cols (outputs)
const int NUM_ROWS = 7;
const int NUM_COLS = 8;

// == MIDI DEFINITIONS ==
const int MIDI_BAUD_RATE = 115200;
const uint8_t MIDI_CHANNEL = 1; 
const uint8_t STARTING_NOTE = 36; // C2
const uint8_t DEFAULT_VELOCITY = 100;

const uint8_t NOTE_ON_STATUS  = 0x90 | (MIDI_CHANNEL - 1);
const uint8_t NOTE_OFF_STATUS = 0x80 | (MIDI_CHANNEL - 1);

// == PIANO ORDER NOTE MAPPING (REVERSED NUMBERING: 127 - N) ==i have this // == PIANO ORDER NOTE MAPPING (ALL 56 KEYS CORRECTED) ==
// Note: 0 indicates an unused or unmapped key location in the matrix.
const uint8_t MIDI_NOTE_MAP[NUM_ROWS][NUM_COLS] = {
// R0: C2 to F2 (MIDI 36-41). Physical keys use C0-C5. C6/C7 are empty.
 { 89, 88, 87, 86, 85, 84, 0, 0 },  
// R1: F#2 to D#3 (MIDI 42-51). Keys 42-43 use C6, C7. Keys 44-51 use C0-C5.
  { 81, 80, 79, 78, 77, 76, 83, 82 }, 
  
// R2: E3 to B3 (MIDI 52-59). Physical Order: C6, C7, C0, C1, C2, C3, C4, C5
  { 73, 72, 71, 70, 69, 68, 75, 74 }, 
 
// R3: C4 to G4 (MIDI 60-67). Physical Order: C6, C7, C0, C1, C2, C3, C4, C5
  { 65, 64, 63, 62, 61, 60, 67, 66 }, 
  
// R4: G#4 to D#5 (MIDI 68-75). Physical Order: C0, C1, C2, C3, C4, C5, C6, C7 (Sequential)
  { 57, 56, 55, 54, 53, 52, 59, 58 }, 
  
// R5: E5 to B5 (MIDI 76-83). Physical Order: C6, C7, C0, C1, C2, C3, C4, C5
  { 49, 48, 47, 46, 45, 44, 51, 50 },   

// R6: C6 to G6 (MIDI 84-91). Physical Order: C6, C7, C0, C1, C2, C3, C4, C5
  { 41, 40, 39, 38, 37, 36, 43, 42 } 
  
};

// == STATE TRACKING ==
bool lastState[NUM_ROWS][NUM_COLS];

// ------------------------------------------------------------------
// MIDI FUNCTIONS
// ------------------------------------------------------------------
void sendNoteOn(uint8_t note, uint8_t velocity) {
    if (note == 0) return; 
    Serial.write(NOTE_ON_STATUS);
    Serial.write(note);
    Serial.write(velocity);
}

void sendNoteOff(uint8_t note) {
    if (note == 0) return; 
    Serial.write(NOTE_OFF_STATUS);
    Serial.write(note);
    Serial.write(0);
}

// ------------------------------------------------------------------
// SETUP
// ------------------------------------------------------------------
void setup() {
    Serial.begin(MIDI_BAUD_RATE);

    for (int c = 0; c < NUM_COLS; c++) {
        pinMode(colPins[c], OUTPUT);
        digitalWrite(colPins[c], LOW);
    }

    for (int r = 0; r < NUM_ROWS; r++) {
        pinMode(rowPins[r], INPUT_PULLDOWN); 
        for (int c = 0; c < NUM_COLS; c++) {
            lastState[r][c] = false;
        }
    }
}

// ------------------------------------------------------------------
// MAIN LOOP
// ------------------------------------------------------------------
void loop() {
    for (int c = 0; c < NUM_COLS; c++) {
        digitalWrite(colPins[c], HIGH);
        delayMicroseconds(200);

        for (int r = 0; r < NUM_ROWS; r++) {
            int val = digitalRead(rowPins[r]);
            uint8_t midiNote = MIDI_NOTE_MAP[r][c];

            if (val == HIGH && !lastState[r][c]) {
                sendNoteOn(midiNote, DEFAULT_VELOCITY);
                lastState[r][c] = true;
            }

            if (val == LOW && lastState[r][c]) {
                sendNoteOff(midiNote);
                lastState[r][c] = false;
            }
        }
        
        digitalWrite(colPins[c], LOW);
    }
    delay(5); 
}