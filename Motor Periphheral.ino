#include <ArduinoBLE.h>

BLEService AinService("0e9ca384-6fb8-40c0-8fb3-4aa08b25a8f9");
BLEFloatCharacteristic VinLevel("0e9ca384-6fb8-40c0-8fb3-4aa08b25a8f9", BLEWrite | BLENotify | BLERead | BLEBroadcast);
float oldVinLevel = 0.0;

void setup()
{
Serial.begin(9600);
while (!Serial);
if(!BLE.begin())
{
  Serial.println("Starting BLE failed");
  while (1);
}

Serial.print("Sender's mac is ");
Serial.println(BLE.address());
BLE.setLocalName("AinMonitor");
BLE.setAdvertisedService(AinService);
AinService.addCharacteristic(VinLevel);
BLE.addService(AinService);
VinLevel.writeValue(oldVinLevel);


BLE.advertise();
Serial.println("BLE peripheral advertising Ainmonitor...");
VinLevel.broadcast();

}


void loop() {

BLEDevice central = BLE.central();

if(central) {
  Serial.print("Connect to central: ");
  Serial.println(central.address());

  while (central.connected())
  {
    updateVinLevel();
    delay(1000);
  }

  Serial.print("Disconnect from central:");
  Serial.println(central.address());
}
}

void updateVinLevel()
{
  float Vin = analogRead(A0);

  if (Vin != oldVinLevel)
  {
    Serial.print("Voltage Level: ");
    Serial.println(Vin);
    VinLevel.writeValue(Vin);
    oldVinLevel = Vin;
   }

}