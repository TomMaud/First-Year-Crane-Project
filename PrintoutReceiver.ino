/*
  This code is based on athe ArduinoBLE example "Scan" from the central
  examples, and modified to read a float point value from a remote
  nano. the Uuids are the generic examples seen in almost every exeplar code. 
  The user should generate freah, unique codes using https://www.guidgenerator.com/online-guid-generator.aspx
*/

#include <ArduinoBLE.h>

const char uuid[] = "0e9ca384-6fb8-40c0-8fb3-4aa08b25a8f9"; //specific to the intended target nano system
const char local[] = "0e9ca384-6fb8-40c0-8fb3-4aa08b25a8f9"; // giving the characteristic a specific local name "local"


void setup() {
  Serial.begin(9600);
  while (!Serial);

  // begin initialization
  if (!BLE.begin()) {
    Serial.println("starting Bluetooth® Low Energy module failed!");
    while (1);
  }

  Serial.println("BLE scan for a peripheral [sender] device...");

  // start scanning for peripheral
  BLE.scanForUuid(uuid);  // this matches the sender - must be unique
}

void loop() {
  // check if a peripheral has been discovered
  BLEDevice peripheral = BLE.available();

  if (peripheral) {
    //this section of code prints out the main details of the sender
    Serial.println("Discovered a peripheral - details below");
    
    Serial.print("Address: ");
    Serial.println(peripheral.address()); //using a BLE function

    // print the local name, if present
    if (peripheral.hasLocalName()) {
      Serial.print("Sender Name: ");
      Serial.println(peripheral.localName());
    }

    // print the advertised service UUIDs, if present
    if (peripheral.hasAdvertisedServiceUuid()) {
      Serial.print("Service UUID: ");
      for (int i = 0; i < peripheral.advertisedServiceUuidCount(); i++) {
        Serial.print(peripheral.advertisedServiceUuid(i));
        Serial.print(" ");
      }
      Serial.println();
    }

    // print the RSSI
    Serial.print("RSSI: ");
    Serial.println(peripheral.rssi());

    Serial.println();
    BLE.stopScan(); //once you have "acquired" the sender, stop scanning

    Serial.println("Connecting ...");

    if (peripheral.connect()) {
      Serial.println("Connected");

      Serial.println("- Discovering peripheral device attributes, wait 20s...");//need to discover the attributes of the sender
      if (peripheral.discoverAttributes()) {
        Serial.println("* Peripheral device attributes discovered!");
        Serial.println(" ");
      } else {
        Serial.println("* Peripheral device attributes discovery failed!");
        Serial.println(" ");
        peripheral.disconnect();
        return;
      }

      
      if (peripheral) {
        // this section simply counts the number of characteristcis it sees. 
        //It was used to see if there was actually a charcteristic being broadcast
        int characteristicCount = peripheral.characteristicCount(); //using a BLE function

        //Serial.print(characteristicCount);
        Serial.println("characteristics discovered in service");
      } else {
        Serial.println("Peripheral does NOT have service");
      }

      //now we make a local name for the characteristic on this receiver called localp
      //local was setup earlier with the correct uuid
      BLECharacteristic localp = peripheral.characteristic(local);
      
      //following lines were inserted to show if the characteristic was functional
      if (!localp) {
        Serial.println("* Peripheral device does not have characteristic!");
        peripheral.disconnect();
        return;
      } else if (!localp.canWrite()) {
        Serial.println("Peripheral does not have a writable LED characteristic!");
        peripheral.disconnect();
        return;
      } else{
        //shows that localp now has the correct uuid
        Serial.println(localp.uuid());
      }

      float temp = 0.0; 

      while (peripheral.connected()) {
        Serial.println("Reading the characteristic");
        localp.readValue(&temp, sizeof(temp)); //needs to know the value and the size of the data
        Serial.println(temp);
        delay(1000); 
      } 

    } else {
      Serial.println("Failed to connect!");
      return;
    }
  }
}

