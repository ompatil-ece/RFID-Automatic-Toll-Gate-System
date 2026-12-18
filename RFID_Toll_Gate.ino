#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

// RFID connections
#define SS_PIN 10
#define RST_PIN 9

// Output pins
#define SERVO_PIN 6
#define GREEN_LED 4
#define RED_LED 5
#define BUZZER 7

MFRC522 rfid(SS_PIN, RST_PIN);
Servo gateServo;

// Authorized RFID card UID
byte validCards[][4] = {
  {0xF1, 0x52, 0x34, 0x03}
};

const int totalCards =
  sizeof(validCards) / sizeof(validCards[0]);

const int CLOSED_ANGLE = 0;
const int OPEN_ANGLE = 90;

void setup() {
  Serial.begin(9600);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  gateServo.attach(SERVO_PIN);
  gateServo.write(CLOSED_ANGLE);

  SPI.begin();
  rfid.PCD_Init();

  delay(500);

  Serial.println("======================");
  Serial.println("RFID TOLL TAX SYSTEM");
  Serial.println("======================");
  Serial.println("Gate Is Closed");
  Serial.println("Scan Your RFID Card");
}

bool isValidCard() {

  // This example uses 4-byte UIDs
  if (rfid.uid.size != 4) {
    return false;
  }

  for (int i = 0; i < totalCards; i++) {

    bool matched = true;

    for (int j = 0; j < 4; j++) {
      if (rfid.uid.uidByte[j] != validCards[i][j]) {
        matched = false;
        break;
      }
    }

    if (matched) {
      return true;
    }
  }

  return false;
}

void showUID() {
  Serial.print("Card UID: ");

  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) {
      Serial.print("0");
    }

    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");
  }

  Serial.println();
}

void validCardAction() {

  Serial.println("VALID CARD");
  Serial.println("Gate Is Open");

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);

  // Short buzzer sound
  digitalWrite(BUZZER, HIGH);
  delay(200);
  digitalWrite(BUZZER, LOW);

  // Open gate
  gateServo.write(OPEN_ANGLE);

  // Keep gate open for 5 seconds
  delay(5000);

  // Close gate
  gateServo.write(CLOSED_ANGLE);
  digitalWrite(GREEN_LED, LOW);

  Serial.println("Gate Is Closed");
  Serial.println("Scan Next Card");
}

void invalidCardAction() {

  Serial.println("INVALID CARD");
  Serial.println("This Is Not My Card");

  gateServo.write(CLOSED_ANGLE);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);

  // Warning buzzer: 3 beeps
  for (int i = 0; i < 3; i++) {
    digitalWrite(BUZZER, HIGH);
    delay(200);

    digitalWrite(BUZZER, LOW);
    delay(200);
  }

  digitalWrite(RED_LED, LOW);

  Serial.println("Gate Remains Closed");
  Serial.println("Scan Next Card");
}

void loop() {

  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  showUID();

  if (isValidCard()) {
    validCardAction();
  } else {
    invalidCardAction();
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(500);
}
