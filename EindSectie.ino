/**
 * Sectie van test pendelbaan, software voor type 1 en type 2. 
 * Sensor pinnen zijn anders bij type 2, zie instellingen.h
**/

#include <SerialMenuCmd.h>
#include <CAN.h>
#include <EEPROM.h>
#include "Sensors.h"
#include "Outputs.h"
#include "Instellingen.h"
#include "Menu.h"

// --- sectie id -------
int8_t SectieId = CAN_MY_BASE_ID;
int8_t SectieType = 1;
int8_t NoOfSensors = MUN_INPUTS;

// ------- pinnen -------------

psSensor sensoren[MUN_INPUTS] = {
  psSensor(A0, 0, true),
  psSensor(A1, 1, true),
  psSensor(A2, 2, true),
  psSensor(A3, 3, true),
  psSensor(A6, 4, false),
  psSensor(A7, 5, false),
  psSensor(8, 6, true),
  psSensor(9, 7, true),
  psSensor(7, 8, true)
};

psOutput outputs[NUM_OUTPUTS] = {
  psOutput(3, 0),
  psOutput(4, 1),
  psOutput(5, 2),
  psOutput(6, 3)
};

void setup() {

  EEPROM.get(ADDR_ID, SectieId);
  if (SectieId == 0) {
    SectieId = CAN_MY_BASE_ID;
  }

  EEPROM.get(ADDR_TYPE, SectieType);

  if (SectieType == 2) {
    NoOfSensors = 8;
    sensoren[4].setPin(A4, true);
    sensoren[5].setPin(A5, true);

    pinMode(STATUS_LED, OUTPUT);
  }

  Serial.begin(115200);

  // start the CAN bus at 50 kbps
  if (!CAN.begin(50E3)) {
    Serial.print(F("CAN failed"));
  } else {
    Serial.print(F("Sectie gestart"));
     if (SectieType == 2) { 
      digitalWrite(STATUS_LED, HIGH);
     }
  }
  CAN.onReceive(onReceive);

  if (CmdLine.begin(list, NbCmds, txt_Prompt) == false) {
    Serial.println(F("Menu failed"));
     if (SectieType == 2) { 
      digitalWrite(STATUS_LED, LOW);
     }
  }

  CmdLine.ShowMenu();
  CmdLine.giveCmdPrompt();
}

void loop() {
  uint8_t CmdCode;

  CmdCode = CmdLine.UserRequest();

  if (CmdCode != 0) {
    CmdLine.ExeCommand(CmdCode);
  }
  checkSensors();
}

void checkSensors() {
  for (int i = 0; i < NoOfSensors; i++) {
    if (sensoren[i].isChanged()) {
      CAN.beginPacket(CAN_MASTER_ID);
      CAN.write(SectieId);
      CAN.write(BERICHT_SOORT_SENSOR);
      CAN.write(sensoren[i].id);
      CAN.write(sensoren[i].state);

      Serial.print(" sensor ");
      Serial.print(sensoren[i].id);
      Serial.print(" - ");
      Serial.println(sensoren[i].state);

      CAN.endPacket();
    }
  }
}

void sendSensorStatus() {
  for (int i = 0; i < NoOfSensors; i++) {
    CAN.beginPacket(CAN_MASTER_ID);
    CAN.write(SectieId);
    CAN.write(BERICHT_SOORT_SENSOR);
    CAN.write(sensoren[i].id);
    CAN.write(sensoren[i].state);
    CAN.endPacket();
  }
}

void onReceive(int packetSize) {
  long packetid = CAN.packetId();
  uint8_t sourceid;
  uint8_t soort;
  uint8_t id;
  uint8_t waarde;

  Serial.print("CAN id ");
  Serial.print(packetid);
  Serial.print(" len ");
  Serial.print(packetSize);

  sourceid = CAN.read();
  Serial.print(" source ");
  Serial.print(sourceid);

  if(packetid == SectieId)
    soort = CAN.read();

    switch (soort) {
      case BERICHT_SOORT_STATUS:
        Serial.print(" - status ");
        sendSensorStatus();
        break;
      case BERICHT_SOORT_OUTPUT:
        id = CAN.read();
        waarde = CAN.read();

        Serial.print(" - relais ");
        Serial.print(id);
        Serial.print(" - ");
        Serial.print(waarde);
        outputs[id].setState(waarde);
        break;
      default:
        // doe niets
        break;
  }
  Serial.println();
}

void DisplayStatus(void) {
  Serial.println();
  Serial.println(F("Sectie ------"));
  Serial.print(F("id "));
  Serial.print(SectieId);
  Serial.print(F(" type "));
  Serial.println(SectieType);
  Serial.println();
  Serial.println(F("Sensors -----"));
  Serial.print(F("count "));
  Serial.println(NoOfSensors);
  for (int i = 0; i < NoOfSensors; i++) {
    Serial.print(i);
    Serial.print(" ");
  }
  Serial.println();
  for (int i = 0; i < NoOfSensors; i++) {
    Serial.print(sensoren[i].state);
    Serial.print(" ");
  }
  Serial.println();

  Serial.println(F("Relais -----"));
  for (int i = 0; i < NUM_OUTPUTS; i++) {
    Serial.print(i);
    Serial.print(" ");
  }
  Serial.println();
  for (int i = 0; i < NUM_OUTPUTS; i++) {
    Serial.print(outputs[i].state);
    Serial.print(" ");
  }
  Serial.println();

  CmdLine.giveCmdPrompt();
}

void DisplayMenu(void) {
  CmdLine.ShowMenu();
  CmdLine.giveCmdPrompt();
}

void SetId(void) {
  String aValue = "Enter Id (max 255)";
  if (CmdLine.getStrValue(aValue) == false) {
    Serial.println(F(""));
    Serial.println(F("Entry failure"));
  } else {
    SectieId = atoi(aValue.c_str());
    EEPROM.put(ADDR_ID, SectieId);
  }
  Serial.println(F(""));
  CmdLine.giveCmdPrompt();
}

void SetType(void) {
  String aValue = "Enter sectie type (1/2) ";

  if (CmdLine.getStrValue(aValue) == false) {
    Serial.println(F(""));
    Serial.println(F("Entry failure"));
  } else {
    SectieType = atoi(aValue.c_str());

    if (SectieType == 2) {
      NoOfSensors = 8;
      sensoren[4].setPin(A4, true);
      sensoren[5].setPin(A5, true);
    } else {
      SectieType = 1;
      NoOfSensors = 9;
      sensoren[4].setPin(A6, false);
      sensoren[5].setPin(A7, false);
    }

    EEPROM.put(ADDR_TYPE, SectieType);
  }
  Serial.println(F(""));
  CmdLine.giveCmdPrompt();
}

void SetOutputAan(void) {
  SetOutput(AAN);
};

void SetOutputUit(void) {
  SetOutput(UIT);
};

void SetOutput(uint8_t aState) {
  String aValue = "Geef relais nummer (0-3) ";
  uint8_t rn = 0;

  if (CmdLine.getStrValue(aValue) == false) {
    Serial.println(F(""));
    Serial.println(F("Entry failure"));
  } else {
    rn = atoi(aValue.c_str());
    if (rn < 4) {
      outputs[rn].setState(aState);
    }
  }
  Serial.println(F(""));
  CmdLine.giveCmdPrompt();
};
