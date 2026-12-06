const int PIN_LED_LEFT = 13;
const int PIN_LED_RIGHT = 12;
const int PIN_BTN_LEFT = 2;
const int PIN_BTN_RIGHT = 5;
const int PIN_BUZZER = 8;

const int TONE_LEFT_HZ = 262; 
const int TONE_RIGHT_HZ = 392; 
const int TONE_COUNTDOWN_HZ = 100;
const int TONE_GAME_OVER_HZ = 150;

const int MAX_SEQUENCE_LENGTH = 5;
const int STEP_FLASH_MS = 400;
const int FEEDBACK_FLASH_MS = 250;
const int STEP_GAP_MS = 180;
const int LEVEL_PAUSE_MS = 600;
const int DEBOUNCE_DELAY_MS = 10;

const int INPUT_LEFT = 0;
const int INPUT_RIGHT = 1;
const int INPUT_RESTART = -2;

void configureHardware() {
pinMode(PIN_LED_LEFT, OUTPUT);
pinMode(PIN_LED_RIGHT, OUTPUT);
pinMode(PIN_BTN_LEFT, INPUT);
pinMode(PIN_BTN_RIGHT, INPUT);
pinMode(PIN_BUZZER, OUTPUT);
}

char stepToLabel(int stepValue) {
return (stepValue == INPUT_LEFT) ? 'L' : 'R';
}

int getLedPinForStep(int stepValue) {
return (stepValue == INPUT_LEFT) ? PIN_LED_LEFT : PIN_LED_RIGHT;
}

int getToneForStep(int stepValue) {
return (stepValue == INPUT_LEFT) ? TONE_LEFT_HZ : TONE_RIGHT_HZ;
}

void pulseIndicator(int ledPin, int frequencyHz, int onDurationMs, int offDurationMs) {
digitalWrite(ledPin, HIGH);
tone(PIN_BUZZER, frequencyHz);
delay(onDurationMs);
noTone(PIN_BUZZER);
digitalWrite(ledPin, LOW);
if (offDurationMs > 0) {
delay(offDurationMs);
}
}

void pulseBothIndicators(int frequencyHz, int onDurationMs, int offDurationMs) {
digitalWrite(PIN_LED_LEFT, HIGH);
digitalWrite(PIN_LED_RIGHT, HIGH);
tone(PIN_BUZZER, frequencyHz);
delay(onDurationMs);
noTone(PIN_BUZZER);
digitalWrite(PIN_LED_LEFT, LOW);
digitalWrite(PIN_LED_RIGHT, LOW);
if (offDurationMs > 0) {
delay(offDurationMs);
}
}

void printStartPrompt() {
Serial.println("Welcome!\nPress both buttons to start and restart your game");
}

void runCountdown() {
const int COUNTDOWN_START = 3;
const int COUNTDOWN_ON_MS = 600;
const int COUNTDOWN_OFF_MS = 400;

Serial.println("\nGame starting...");
for (int remaining = COUNTDOWN_START; remaining >= 1; remaining--) {
Serial.println(remaining);
pulseBothIndicators(TONE_COUNTDOWN_HZ, COUNTDOWN_ON_MS, COUNTDOWN_OFF_MS);
}
}

void waitForButtonRelease() {
while (digitalRead(PIN_BTN_LEFT) == HIGH || digitalRead(PIN_BTN_RIGHT) == HIGH) {
delay(DEBOUNCE_DELAY_MS);
}
}

bool areStartButtonsPressed() {
return digitalRead(PIN_BTN_LEFT) == HIGH && digitalRead(PIN_BTN_RIGHT) == HIGH;
}

int readPlayerInput() {
static int totalInputsRecorded = 0;

while (true) {
if (areStartButtonsPressed()) {
delay(FEEDBACK_FLASH_MS);
return INPUT_RESTART;
}

if (digitalRead(PIN_BTN_LEFT) == HIGH) {
totalInputsRecorded++;
pulseIndicator(PIN_LED_LEFT, TONE_LEFT_HZ, FEEDBACK_FLASH_MS, 0);
while (digitalRead(PIN_BTN_LEFT) == HIGH) {
delay(DEBOUNCE_DELAY_MS);
}
return INPUT_LEFT;
}

if (digitalRead(PIN_BTN_RIGHT) == HIGH) {
totalInputsRecorded++;
pulseIndicator(PIN_LED_RIGHT, TONE_RIGHT_HZ, FEEDBACK_FLASH_MS, 0);
while (digitalRead(PIN_BTN_RIGHT) == HIGH) {
delay(DEBOUNCE_DELAY_MS);
}
return INPUT_RIGHT;
}

delay(DEBOUNCE_DELAY_MS);
}
}

void printSequenceLine(const int sequence[], int length) {
Serial.print("LED sequence: ");
for (int i = 0; i < length; i++) {
Serial.print(stepToLabel(sequence[i]));
}
Serial.println();
}

void playSequence(const int sequence[], int length) {
for (int i = 0; i < length; i++) {
int step = sequence[i];
pulseIndicator(getLedPinForStep(step), getToneForStep(step), STEP_FLASH_MS, STEP_GAP_MS);
}
}

int evaluatePlayerRound(const int sequence[], int levelLength) {
Serial.print("You pressed: ");

for (int stepIndex = 0; stepIndex < levelLength; stepIndex++) {
int playerMove = readPlayerInput();
if (playerMove == INPUT_RESTART) {
Serial.println("\nRestarting...");
return -1;
}

Serial.print(stepToLabel(playerMove));

if (playerMove != sequence[stepIndex]) {
Serial.println();
return 0;
}
}

Serial.println();
return 1;
}

void handleGameOver() {
const int FLASH_CYCLES = 3;
const int FLASH_ON_MS = 200;
const int FLASH_OFF_MS = 200;

Serial.println("Wrong! Game Over!");
for (int cycle = 0; cycle < FLASH_CYCLES; cycle++) {
pulseBothIndicators(TONE_GAME_OVER_HZ, FLASH_ON_MS, FLASH_OFF_MS);
}
Serial.println("\nPress both buttons to start and restart your game");
}

void playSimonSaysSession() {
int sequence[MAX_SEQUENCE_LENGTH];
int currentLevel = 0;

runCountdown();

while (currentLevel < MAX_SEQUENCE_LENGTH) {
sequence[currentLevel] = random(INPUT_LEFT, INPUT_RIGHT + 1);
currentLevel++;

Serial.print("\nLevel ");
Serial.print(currentLevel);
Serial.println(":");

printSequenceLine(sequence, currentLevel);
playSequence(sequence, currentLevel);

int roundResult = evaluatePlayerRound(sequence, currentLevel);
if (roundResult == -1) {
return;
}
if (roundResult == 0) {
handleGameOver();
return;
}

Serial.print("Yipeee! Move to Level ");
Serial.print(currentLevel + 1);
Serial.println("!");
delay(LEVEL_PAUSE_MS);
}

Serial.println("You have officially become Simon! Press both buttons to play again.");
}

void setup() {
configureHardware();
Serial.begin(9600);
randomSeed(analogRead(A0));
printStartPrompt();
}

void loop() {
//if (areStartButtonsPressed()) {
delay(FEEDBACK_FLASH_MS);
waitForButtonRelease();
playSimonSaysSession();
//}
}