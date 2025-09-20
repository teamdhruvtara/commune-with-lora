#include <SoftwareSerial.h>

SoftwareSerial lora(2, 3); // RX=D2, TX=D3
int ledPin=11;
void setup() {
  Serial.begin(9600);
  lora.begin(115200);

  // LoRa module setup
  lora.println("AT+ADDRESS=2"); 
  delay(500);      // Node 2 address
  lora.println("AT+NETWORKID=5");
  delay(500);   
  lora.println("AT+PARAMETER=12,7,1,4");
  delay(500);   
  lora.println("AT+BAND=865000000");
  delay(500);     
  Serial.println("LoRa Receiver Ready");
  pinMode(11,OUTPUT);
}

void loop() {
  if (lora.available()) {
    String data = lora.readStringUntil('\n');
    Serial.println("Received: " + data);
    
    if (data.indexOf("ON") > 0) {
      digitalWrite(ledPin, HIGH);
      Serial.println("LED ON");
      Serial.println("ALERT !!");
    }
    else if (data.indexOf("OFF") > 0) {
      digitalWrite(ledPin, LOW);
      Serial.println("LED OFF");
  }
}
}