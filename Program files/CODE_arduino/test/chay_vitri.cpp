#include <Arduino.h>
#include <AccelStepper.h>
#include <MultiStepper.h>
//
//int step_X = 30; int Dir_X = 32; int ena_X = 34;
//int step_Y = 60; int Dir_Y = 61; int ena_Y = 56;
//int step_Z = 49; int Dir_Z = 47; int ena_Z = 62;

 int step_X = 36; int Dir_X = 40; int ena_X = 38;
 int step_Y = 42; int Dir_Y = 44; int ena_Y = 46;
 int step_Z = 48; int Dir_Z = 50; int ena_Z = 52;

AccelStepper Step_X(1, step_X, Dir_X, ena_X);
AccelStepper Step_Y(1, step_Y, Dir_Y, ena_Y);
AccelStepper Step_Z(1, step_Z, Dir_Z, ena_Z);

#define end_X  A2  //Công tắc hành trình
#define end_Y  A1
#define end_Z  A0

void home_X()
{
  int homeX = 0; 
  Step_X.setMaxSpeed(200);      //tốc độ max là 100
  Step_X.setAcceleration(200);  //gia tốc là 100
  Step_X.enableOutputs();       //cấp nguồn cho động cơ

  while(digitalRead(end_X)==1)  //kiểm tra xem CTHT có nhấn chưa
  {
    Step_X.moveTo(homeX); //nếu end_X = 0 sẽ di chuyển động cơ X đến homeX = 0
    homeX ++;
    Step_X.run();
//     Step_X.setSpeed(50); //tốc độ -20
//     Step_X.runSpeed();  ;
  }
  Step_X.setCurrentPosition(0); //khi CTHT nhấn (end_X = 1) thì set vị trí đó là 0

  homeX = 0;
}

void home_Z()
{
  int homeZ = 0; 
  Step_Z.setMaxSpeed(100);      //tốc độ max là 100
  Step_Z.setAcceleration(100);  //gia tốc là 100
  Step_Z.enableOutputs();       //cấp nguồn cho động cơ

  while(digitalRead(end_Z)==1)  //kiểm tra xem CTHT có nhấn chưa
  {
    Step_Z.moveTo(homeZ); //nếu end_X = 0 sẽ di chuyển động cơ X đến homeX = 0
    homeZ --;
    Step_Z.run();
  }
  Step_Z.setCurrentPosition(0); //khi CTHT nhấn (end_X = 1) thì set vị trí đó là 0

  homeZ = 0;
}
void home_Y()
{
  int homeY = 0; 
  Step_Y.setMaxSpeed(100);      //tốc độ max là 100
  Step_Y.setAcceleration(100);  //gia tốc là 100
  Step_Y.enableOutputs();       //cấp nguồn cho động cơ

  while(digitalRead(end_Y)==1)  //kiểm tra xem CTHT có nhấn chưa
  {
    Step_Y.moveTo(homeY); //nếu end_X = 0 sẽ di chuyển động cơ X đến homeX = 0
    homeY ++;
    Step_Y.run();
  }
  Step_Y.setCurrentPosition(0); //khi CTHT nhấn (end_X = 1) thì set vị trí đó là 0

  homeY = 0;
}

void home_YZ()
{
  int homeY = 0; int homeZ = 0;

  Step_Y.setMaxSpeed(100);
  Step_Y.setAcceleration(100);
  Step_Z.setMaxSpeed(100);
  Step_Z.setAcceleration(100);  
  Step_Y.enableOutputs();
  Step_Z.enableOutputs();

  while(digitalRead(end_Y)==1 and digitalRead(end_Z)==1)
  {
    Step_Y.moveTo(homeY);
    Step_Z.moveTo(homeZ);
    homeY ++;
    homeZ --;
    Step_Y.run();
    Step_Z.run();
  }

  while(digitalRead(end_Y)==1)
  {
    Step_Y.moveTo(homeY);
    homeY ++;
    Step_Y.run();
  }
  Step_Y.setCurrentPosition(0);

  while(digitalRead(end_Z)==1)
  {
    Step_Z.moveTo(homeZ);
    homeZ ++;
    Step_Z.run();        
  }
  Step_Z.setCurrentPosition(0);
  homeY = 0; homeZ = 0;  
}

void setup() 
{
  pinMode(end_X, INPUT_PULLUP);
  pinMode(end_Y, INPUT_PULLUP);
  pinMode(end_Z, INPUT_PULLUP);

  Step_X.setEnablePin(38);  //chân 38 là chân cấp nguồn cho động cơ
  Step_X.setPinsInverted(false, false, true);
  Step_Y.setEnablePin(46);
  Step_Y.setPinsInverted(false, false, true);
  Step_Z.setEnablePin(52);
  Step_Z.setPinsInverted(false, false, true);    

    home_Y();
    home_Z();
    home_YZ();
    home_X();
}

void loop() 
{
  
}
