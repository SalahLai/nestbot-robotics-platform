#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 rfid(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  // Default MIFARE Classic Key A (all 0xFF)
  for (byte i = 0; i < 6; i++) {
    key.keyByte[i] = 0xFF;
  }

  Serial.println("RFID Reader/Writer Ready.");
}

void loop() {
  // Wait for card
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;

  // Block to use
  byte block = 1;

  // Write to RFID
  if (writeToRFIDBlock(block, "NovaGPT Was Here")) {
    Serial.println("✅ Write successful.");
  } else {
    Serial.println("❌ Write failed.");
  }

  delay(1000); // Short delay

  // Read from RFID
  String data = readFromRFIDBlock(block);
  if (data != "") {
    Serial.print("📖 Read from block ");
    Serial.print(block);
    Serial.print(": ");
    Serial.println(data);
  } else {
    Serial.println("❌ Read failed.");
  }

  delay(3000);
}

// ✅ Write Function
bool writeToRFIDBlock(byte blockNumber, String data) {
  byte buffer[16];
  byte len = data.length();
  if (len > 16) len = 16;
  for (byte i = 0; i < len; i++) {
    buffer[i] = data[i];
  }
  for (byte i = len; i < 16; i++) {
    buffer[i] = ' ';
  }

  MFRC522::StatusCode status = rfid.PCD_Authenticate(
    MFRC522::PICC_CMD_MF_AUTH_KEY_A,
    blockNumber, &key, &(rfid.uid)
  );
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Auth failed: ");
    Serial.println(rfid.GetStatusCodeName(status));
    return false;
  }

  status = rfid.MIFARE_Write(blockNumber, buffer, 16);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Write failed: ");
    Serial.println(rfid.GetStatusCodeName(status));
    return false;
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  return true;
}

// ✅ Read Function
String readFromRFIDBlock(byte blockNumber) {
  byte buffer[18];
  byte size = sizeof(buffer);

  MFRC522::StatusCode status = rfid.PCD_Authenticate(
    MFRC522::PICC_CMD_MF_AUTH_KEY_A,
    blockNumber, &key, &(rfid.uid)
  );
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Auth failed: ");
    Serial.println(rfid.GetStatusCodeName(status));
    return "";
  }

  status = rfid.MIFARE_Read(blockNumber, buffer, &size);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Read failed: ");
    Serial.println(rfid.GetStatusCodeName(status));
    return "";
  }

  String result = "";
  for (byte i = 0; i < 16; i++) {
    result += (char)buffer[i];
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  return result.trim(); // remove padding spaces
}
