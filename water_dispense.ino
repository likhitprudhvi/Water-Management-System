#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD setup
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Keypad setup
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {11, 10, 9, 8};
byte colPins[COLS] = {7, 6, 5, 4};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Flow sensor
const int flowSensorPin = 2;
volatile int pulseCount = 0;

// Solenoid valve
const int valvePin = 3;

// Variables
float flowRate;
float totalLiters = 0;
float targetVolume = 0;
bool startDispense = false;

// Predefined volumes
float volumes[] = {0.5, 1, 1.5, 2, 2.5, 3};

// Interrupt function
void pulseCounter() {
  pulseCount++;
}

void setup() {

  lcd.begin(16,2);
  lcd.backlight();

  pinMode(flowSensorPin, INPUT);
  attachInterrupt(digitalPinToInterrupt(flowSensorPin), pulseCounter, RISING);

  pinMode(valvePin, OUTPUT);
  digitalWrite(valvePin, HIGH); // Valve closed

  resetSystem();
}

void loop() {

  char key = keypad.getKey();

  // Reset system using D key
  if(key == 'D'){
    lcd.clear();
    lcd.print("Restarting...");
    delay(2000);
    resetSystem();
  }

  // Select volume
  if(!startDispense && key >= '1' && key <= '6'){
    int index = key - '1';
    targetVolume = volumes[index];
    startDispense = true;

    lcd.clear();
    lcd.print("Target:");
    lcd.setCursor(0,1);
    lcd.print(targetVolume);
    lcd.print(" L");

    delay(2000);

    lcd.clear();
    lcd.print("Dispensing...");
    digitalWrite(valvePin, LOW); // Open valve
  }

  // Dispensing process
  if(startDispense){

    flowRate = pulseCount / 7.5;
    totalLiters += (flowRate / 60);
    pulseCount = 0;

    lcd.setCursor(0,1);
    lcd.print("Total:");
    lcd.print(totalLiters,2);
    lcd.print("L ");

    if(totalLiters >= targetVolume){
      digitalWrite(valvePin, HIGH); // Close valve
      lcd.clear();
      lcd.print("Completed!");
      lcd.setCursor(0,1);
      lcd.print("Valve Closed");
      delay(3000);
      resetSystem();
    }

    delay(1000);
  }
}

// Reset function
void resetSystem(){

  totalLiters = 0;
  targetVolume = 0;
  startDispense = false;

  lcd.clear();
  lcd.print("Press 1-6");
  lcd.setCursor(0,1);
  lcd.print("Set Volume");

  digitalWrite(valvePin, HIGH);
}
