#include <Arduino.h>
//int end_X = 14;
//bool gt_nut_on;
//
//void setup() 
//{
//  Serial.begin(9600);
//  pinMode(end_X, INPUT_PULLUP);
//  pinMode(2, OUTPUT);
//}
//
//void loop() 
//{
//  gt_nut_on = digitalRead(end_X);
//  Serial.println(gt_nut_on);
////  delay(100);
//}


//TEST LED QUA RELAY
int pin_switch = 14;
 
void setup() 
{
    pinMode(pin_switch, OUTPUT); 
}
 
void loop()
{ 
    digitalWrite(pin_switch, LOW);
    delay(1000);
    digitalWrite(pin_switch, HIGH);
    delay(1000);

}