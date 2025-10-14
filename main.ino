/* 

Code written by Microcontroller Design
Team 2332!

Note: We have left comments and notes to
help judges such as you understand our
code and logic better! We have also included
our "pseudocode" which is 'code' written
in english to help other know what your
code does.

*/

// Libraries for working with external components
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <SPI.h>
#include <MFRC522.h>

// Component setup (servo, lcd, etc.)
#define SS_PIN 10
#define RST_PIN 7

MFRC522 rfid(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;
LiquidCrystal_I2C lcd(0x27,16,2);
Servo servo;

// Component pins/locations
const int button1 = 6;
const int button2 = 5;
const int button3 = 4;
const int button4 = 3;
const int buzzer = 2;

int button1State = 0;
int button2State = 0;
int button3State = 0;
int button4State = 0;

String UID = "CE 9A 43 02";

// This runs before the main program is run
void setup() {
  // LCD screen Setup
  lcd.init();
  lcd.init();
  lcd.backlight();

  // Servo motor setup
  servo.attach(8);
  servo.write(0);

  // Begin the serial monitor
  Serial.begin(9600);

  // RFID sensor setup
  SPI.begin();
  rfid.PCD_Init();

  // Button setup
  pinMode(button1, INPUT);
  pinMode(button2, INPUT);
  pinMode(button3, INPUT);
  pinMode(button4, INPUT);

  // Buzzer setup
  pinMode(buzzer, OUTPUT);
}

// This is the main programming
void loop()
{
  // Variables that store our questions and answers
  // so that our code is more efficient.
  String questions[] = {
    "Q1: Color of sun?",
    "Q2: 2+2=?",
    "Q3: Earth shape?",
    "Q4: Water is H2?"
  };

  const char* options[4][4] = {
    {"A: Yellow", "B: Blue", "C: Red", "D: Tan"},
    {"A: 5", "B: 3", "C: 4", "D: 2"},
    {"A: Oval", "B: Flat", "C: Cube", "D: Sphere"},
    {"A: P", "B: O", "C: Q", "D: Y"}
  };

  char correctAnswers[] = {'A', 'C', 'D', 'B'};

  lcd.setCursor(4, 0);
  lcd.print("Welcome!");
  lcd.setCursor(1, 1);
  lcd.print("Scan your card");

  // RFID Scanner setup
  if ( ! rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if ( ! rfid.PICC_ReadCardSerial()) {
    return;
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scanning");
  Serial.print("NUID tag is :");
  String ID = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    lcd.print(".");
    ID.concat(String(rfid.uid.uidByte[i] < 0x10 ? " 0" : " "));
    ID.concat(String(rfid.uid.uidByte[i], HEX));
    delay(300);
  }
  ID.toUpperCase();

  // The following runs if the rfid card is correct
  if (ID.substring(1) == UID) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Happy Birthday!");
    lcd.setCursor(0, 1);
    lcd.print("Let's start!");
    delay(2000);
    lcd.clear();

    for (int i = 0; i < 4; i++) {
      bool correct = false;

      while (!correct) {
        // Shows each question only if the previous one
        // was answered correctly
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print(questions[i]);
        delay(1500);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print(options[i][0]); 
        lcd.setCursor(9, 0);
        lcd.print(options[i][1]); 
        lcd.setCursor(0, 1);
        lcd.print(options[i][2]); 
        lcd.setCursor(9, 1);
        lcd.print(options[i][3]);

        char pressed = waitForButtonPress();

        if (pressed == correctAnswers[i]) {
          // When a question is answered correctly:
          correct = true;
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Correct!");
          tone(buzzer, 1000, 200);
          delay(250);
          noTone(buzzer);
        } else {
          // When a question is answered incorrectly:
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Incorrect!");
          lcd.setCursor(0, 1);
          lcd.print("Try again!");
          tone(buzzer, 400, 400);
          delay(250);
          noTone(buzzer);
        }
        delay(2000);
      }
    }

    // This runs when all questions have been
    // answered and opens up the box
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("You did it!");
    servo.write(90);
    tone(2, 880, 200); delay(250);
    tone(2, 988, 200); delay(250);
    tone(2, 1047, 400); delay(500);
    noTone(2);
    delay(30000);
    lcd.clear();
    // Reset
    servo.write(0);

  } else { // <- This runs if the card is not correct
    lcd.clear();
    lcd.setCursor(1, 0);
    lcd.print("Access denied!");
    lcd.setCursor(0, 1);
    lcd.print("Please try later!");
    delay(1500);
    lcd.clear();
  }
}

// Instead of writing the same code over and over again
// we use this function to keep our code cleaner
char waitForButtonPress() {
  while (true) {
    if (digitalRead(button1) == HIGH) {
      delay(200); 
      while (digitalRead(button1) == HIGH);
      return 'A';
    }
    if (digitalRead(button2) == HIGH) {
      delay(200);
      while (digitalRead(button2) == HIGH);
      return 'B';
    }
    if (digitalRead(button3) == HIGH) {
      delay(200);
      while (digitalRead(button3) == HIGH);
      return 'C';
    }
    if (digitalRead(button4) == HIGH) {
      delay(200);
      while (digitalRead(button4) == HIGH);
      return 'D';
    }
    delay(10);
  }
}
