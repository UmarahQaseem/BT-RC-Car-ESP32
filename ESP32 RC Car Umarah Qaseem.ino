//Umarah Qaseem
#include "BluetoothSerial.h"

BluetoothSerial SerialBT;
#define ENA 2
#define IN1 4
#define IN2 5
#define IN3 18
#define IN4 19
#define ENB 21

int Speed = 4095; //0-4095

void setup() {
  Serial.begin(115200);
  SerialBT.begin("UMQ BT"); //Set your custom Bluetooth device name (ESP bluetooth)
  Serial.println("The device started, now you can pair it with bluetooth!");

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

}
void loop() {
  if (SerialBT.available()) {
    //String value = SerialBT.readString();
    char value = SerialBT.read();
    Serial.println(value);

    if (value == 'F') {  
      //Some apps use U as UP
      //These characters are usually customizable in the apps which are sent by them. So check the app which you will use from playstore once.
      Forward();
    } else if (value == 'B') {  //D
      Backward();
    } else if (value == 'L') {
      Left();
    } else if (value == 'R') {
      Right();
    } else {
      Stop();
    }
  }
}

void Forward() {
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}
void Backward() {
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}
void Stop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
void Left() { 
   analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); //right move, left stop so it will pivot on left and turn left
  digitalWrite(IN4, LOW);

}
void Right() {
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, HIGH); //left move, right stop so it will pivot on right and turn right
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);  
 
}







