#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9
#define BUZZER_PIN 4

MFRC522 mfrc522(SS_PIN, RST_PIN);

// --- UID RFID ANDA ---
String uidP1 = "53fc5c29"; 
String uidP2 = "a1ed4f1b"; 
String uidReset = "01f15d7b"; // UID Gantungan Anda

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  if ( ! mfrc522.PICC_IsNewCardPresent()) return;
  if ( ! mfrc522.PICC_ReadCardSerial()) return;

  String uidSekarang = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if(mfrc522.uid.uidByte[i] < 0x10) uidSekarang += "0"; 
    uidSekarang += String(mfrc522.uid.uidByte[i], HEX);
  }

  if (uidSekarang == uidP1) {
    Serial.print('A'); 
    tone(BUZZER_PIN, 1000, 200);
  } 
  else if (uidSekarang == uidP2) {
    Serial.print('B'); 
    tone(BUZZER_PIN, 1500, 200);
  }
  else if (uidSekarang == uidReset) {
    Serial.print('R'); // Perintah Reset
    tone(BUZZER_PIN, 500, 500); 
  }

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
  delay(1000); 
}