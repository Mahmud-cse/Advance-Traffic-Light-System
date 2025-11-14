const int car_red    = 9;
const int car_yellow = 10;
const int car_green  = 11;
const int pedRed     = 8;
const int pedGreen   = 13;
const int buttonPin  = 5;

// Seven-segment display pins
const int segA = A0;
const int segB = A1;
const int segC = A2;
const int segD = A3;
const int segE = A4;
const int segF = A5;
const int segG = 2;

const unsigned long UNIT_MS        = 1000UL;
const unsigned long CAR_GREEN_T    = 10 * UNIT_MS;  
const unsigned long CAR_GREEN_MIN  = 3  * UNIT_MS;  
const unsigned long CAR_YELLOW_T   = 5  * UNIT_MS;  
const unsigned long PED_GREEN_T    = 7  * UNIT_MS;  
const unsigned long DEBOUNCE_MS    = 50UL;

int state = 0;

unsigned long stateStart = 0;
bool pedReq = false;

// Debounce variables
int lastButtonRaw = HIGH;
unsigned long lastBounceTime = 0;
int stableState = HIGH;
int lastStableState = HIGH;

// Seven-segment digit patterns (for common cathode)
const bool digitPatterns[10][7] = {
  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}  // 9
};

void setLights(bool cR, bool cY, bool cG, bool pR, bool pG) {
  digitalWrite(car_red,    cR ? HIGH : LOW);
  digitalWrite(car_yellow, cY ? HIGH : LOW);
  digitalWrite(car_green,  cG ? HIGH : LOW);
  digitalWrite(pedRed,     pR ? HIGH : LOW);
  digitalWrite(pedGreen,   pG ? HIGH : LOW);
}

void displayDigit(int digit) {
  if (digit < 0 || digit > 9) {
    digitalWrite(segA, LOW);
    digitalWrite(segB, LOW);
    digitalWrite(segC, LOW);
    digitalWrite(segD, LOW);
    digitalWrite(segE, LOW);
    digitalWrite(segF, LOW);
    digitalWrite(segG, LOW);
    return;
  }
  
  digitalWrite(segA, digitPatterns[digit][0] ? HIGH : LOW);
  digitalWrite(segB, digitPatterns[digit][1] ? HIGH : LOW);
  digitalWrite(segC, digitPatterns[digit][2] ? HIGH : LOW);
  digitalWrite(segD, digitPatterns[digit][3] ? HIGH : LOW);
  digitalWrite(segE, digitPatterns[digit][4] ? HIGH : LOW);
  digitalWrite(segF, digitPatterns[digit][5] ? HIGH : LOW);
  digitalWrite(segG, digitPatterns[digit][6] ? HIGH : LOW);
}

void setup() {
  Serial.begin(9600);
  Serial.println("=== TRAFFIC LIGHT DEBUG ===");
  
  pinMode(car_red, OUTPUT);
  pinMode(car_yellow, OUTPUT);
  pinMode(car_green, OUTPUT);
  pinMode(pedRed, OUTPUT);
  pinMode(pedGreen, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  
  pinMode(segA, OUTPUT);
  pinMode(segB, OUTPUT);
  pinMode(segC, OUTPUT);
  pinMode(segD, OUTPUT);
  pinMode(segE, OUTPUT);
  pinMode(segF, OUTPUT);
  pinMode(segG, OUTPUT);

  // Start: cars green, pedestrians red
  setLights(false, false, true, true, false);
  state = 0;
  stateStart = millis();
  
  Serial.println("Setup complete. Starting at state 0 (CAR GREEN)");
  Serial.print("stateStart = ");
  Serial.println(stateStart);
}

void loop() {
  // --- Read & debounce button ---
  int raw = digitalRead(buttonPin);
  if (raw != lastButtonRaw) {
    lastBounceTime = millis();
    lastButtonRaw = raw;
  }
  if ((millis() - lastBounceTime) >= DEBOUNCE_MS) {
    if (raw != stableState) {
      lastStableState = stableState;
      stableState = raw;
      if (lastStableState == HIGH && stableState == LOW) {
        pedReq = true;
        Serial.println(">>> BUTTON PRESSED! pedReq = true");
      }
    }
  }

  unsigned long currentTime = millis();
  unsigned long elapsed = currentTime - stateStart;
  int countdown = 0;

  // Debug output every second
  static unsigned long lastDebug = 0;
  if (currentTime - lastDebug >= 1000) {
    Serial.print("State: ");
    Serial.print(state);
    Serial.print(" | Elapsed: ");
    Serial.print(elapsed / 1000);
    Serial.print("s | Countdown: ");
    lastDebug = currentTime;
  }

  switch (state) {
    case 0: { // CAR_GREEN, PED_RED
      setLights(false, false, true, true, false);
      
      // Calculate countdown
      unsigned long remainingGreen;
      if (pedReq && elapsed >= CAR_GREEN_MIN) {
        remainingGreen = 0;
      } else {
        remainingGreen = CAR_GREEN_T - elapsed;
      }
      unsigned long totalWait = remainingGreen + CAR_YELLOW_T;
      countdown = (totalWait / 1000) + 1;
      if (countdown > 9) countdown = 9;
      displayDigit(countdown);
      
      if (currentTime - lastDebug >= 1000) {
        Serial.println(countdown);
      }
      
      // State transitions
      if (pedReq && elapsed >= CAR_GREEN_MIN) {
        Serial.println(">>> TRANSITION: Button pressed, going to YELLOW");
        state = 1;
        stateStart = millis();
      }
      else if (elapsed >= CAR_GREEN_T) {
        Serial.println(">>> TRANSITION: Timer expired, going to YELLOW");
        state = 1;
        stateStart = millis();
      }
      break;
    }

    case 1: { // CAR_YELLOW, PED_RED
      setLights(false, true, false, true, false);
      
      unsigned long remainingYellow = CAR_YELLOW_T - elapsed;
      countdown = (remainingYellow / 1000) + 1;
      if (countdown > 9) countdown = 9;
      displayDigit(countdown);
      
      if (currentTime - lastDebug >= 1000) {
        Serial.println(countdown);
      }
      
      if (elapsed >= CAR_YELLOW_T) {
        Serial.println(">>> TRANSITION: Yellow done, going to PED GREEN");
        state = 2;
        stateStart = millis();
      }
      break;
    }

    case 2: { // CAR_RED, PED_GREEN
      setLights(true, false, false, false, true);
      displayDigit(-1);
      
      if (currentTime - lastDebug >= 1000) {
        Serial.println("OFF (ped crossing)");
      }
      
      if (elapsed >= PED_GREEN_T) {
        Serial.println(">>> TRANSITION: Ped green done, going back to CAR GREEN");
        pedReq = false;
        state = 0;
        stateStart = millis();
      }
      break;
    }
  }
}

