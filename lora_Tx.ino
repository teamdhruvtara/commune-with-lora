#include <SoftwareSerial.h>
// Pulse Sensor BPM Reading using PulseSensor Playground Library
#define USE_ARDUINO_INTERRUPTS true
#include <PulseSensorPlayground.h>

SoftwareSerial LoRa(2, 3); // RX = 2, TX = 3
int switchpin=7;

const int pulsePin = A0;   // Pulse Sensor connected to A0
PulseSensorPlayground pulseSensor;


void setup() {
  Serial.begin(9600);   // For Serial Monitor
  LoRa.begin(115200);     // LoRa default baud

  Serial.println("RYLR998 LoRa Transmitter Ready!");

  // Configure LoRa module
  LoRa.println("AT+ADDRESS=1");        // This node address = 1
  delay(500);
  LoRa.println("AT+NETWORKID=5");      // Network ID = 5
  delay(500);
  LoRa.println("AT+PARAMETER=12,7,1,4");
  delay(500);
  LoRa.println("AT+BAND=865000000");   // Frequency (India = 865MHz)
  delay(500);
  pinMode(switchpin,INPUT);
  pulseSensor.analogInput(pulsePin);
pulseSensor.setThreshold(550);  // Adjust as needed

if (pulseSensor.begin()) {
    Serial.println("Pulse Sensor ready!");
  }
}

void loop() {

  int switchState = digitalRead(switchpin);
  Serial.println(switchState);
  int myBPM = pulseSensor.getBeatsPerMinute();

  if (pulseSensor.sawStartOfBeat()) {
    Serial.print("💓 Heart Beat detected! BPM: ");
    Serial.println(myBPM);
    String bp=String(myBPM);
    String command = "AT+SEND=2," + String(bp.length()) + "," + bp;
    LoRa.println(command);

    Serial.print("Sent: ");
    Serial.println(bp);

  delay(2000);
  }

  if (switchState == LOW) {  // Switch pressed
    LoRa.println("AT+SEND=2,3,OFF");   // Send ON to node 1
    Serial.println("Sent: OFF");
    delay(500); // debounce
  } else {
    LoRa.println("AT+SEND=2,2,ON");  // Send OFF to node 1
    Serial.println("Sent: ON");
    delay(500); // debounce
  }
  delay(2000); // send every 2 seconds
}