#include <Arduino.h>  
#include <LiquidCrystal_I2C.h> // LCD
#include <AccelStepper.h> // động cơ bước 
#include <HX711.h> //loadcell
#include "Servo.h"// động cơ servo 
#include <MultiStepper.h> // dco bước_arduino

int indexColor;
int a, b, c, d; // biến đọc màu 

int sl1,sl2,sl3,sl4,sl5,sl6; // biến số lượng sp 
int step_X = 36; int Dir_X = 40; int ena_X = 38; //setup chân tb6560 đk robot 
int step_Y = 42; int Dir_Y = 44; int ena_Y = 46;
int step_Z = 48; int Dir_Z = 50; int ena_Z = 52;

AccelStepper Step_X(1, step_X, Dir_X, ena_X);
AccelStepper Step_Y(1, step_Y, Dir_Y, ena_Y);
AccelStepper Step_Z(1, step_Z, Dir_Z, ena_Z);

#define end_X  A2  //công tác hành trình
#define end_Y  A1
#define end_Z  A0

int motor_hut = 26;
int DC_bangtai = 28;

#define CB_ong     10 // phát hiện có vật 
#define CB_vitri   9 //vtri robot gấp vật 
#define CB_hopden  4 //dừng để thu thập ảnh 
bool gt_cb_ong; bool gt_cb_vitri; bool gt_cb_hopden;

Servo servo_load;
Servo servo_hop;

#define calibration_factor 974.3456f //biến cua loadcelll
#define LOADCELL_DOUT_PIN  3
#define LOADCELL_SCK_PIN  2
HX711 scale;

int nut_on = A3;
bool gt_nut_on; bool chay = 0;

LiquidCrystal_I2C lcd(0x27, 20, 4);

int phaA = 3; int phaB = 2; // LCD 20x4
int menu = 17; int gtmenu;

unsigned int KT_chay = 1;
byte KL;

unsigned long time_vitri = 0; //biến cho cánh tay robot
byte vitri = 1;

unsigned int R_1 = 0; unsigned int R_2 = 0; unsigned int R_3 = 0; //red
unsigned int B_1 = 0; unsigned int B_2 = 0; unsigned int B_3 = 0; //blue
unsigned int Y_1 = 0; unsigned int Y_2 = 0; unsigned int Y_3 = 0; //yellow

void home_X() // robot về vtri home trục X 
{
  int homeX = 0;
  Step_X.setMaxSpeed(300); // setup thông số điều khiển dco truc X
  Step_X.setAcceleration(400);
  Step_X.enableOutputs();

  while (digitalRead(end_X) == 1) // ctac hanh trinh X nhan 
  {
    Step_X.moveTo(homeX); // cấp xung để động cơ quay theo góc
    homeX ++;
    Step_X.run();
  }
  Step_X.setCurrentPosition(0);

  homeX = 0;
}

void home_YZ() //robot ve home truc YZ 
{
  int homeY = 0; int homeZ = 0;

  Step_Y.setMaxSpeed(400); //setup thông số điều khiển dco truc YZ 
  Step_Y.setAcceleration(400);
  Step_Z.setMaxSpeed(400);
  Step_Z.setAcceleration(400);
  Step_Y.enableOutputs();
  Step_Z.enableOutputs();

  while (digitalRead(end_Y) == 1 and digitalRead(end_Z) == 1) // ctac hanh trinh YZ nhan 
  {
    Step_Y.moveTo(homeY);
    Step_Z.moveTo(homeZ);
    homeZ --;
    homeY ++;
    Step_Y.run();
    Step_Z.run();
  }

  while (digitalRead(end_Z) == 1)
  {
    Step_Z.moveTo(homeZ);
    homeZ --;
    Step_Z.run();
  }
  Step_Z.setCurrentPosition(0);

  while (digitalRead(end_Y) == 1)
  {
    Step_Y.moveTo(homeY);
    homeY ++;
    Step_Y.run();
  }
  Step_Y.setCurrentPosition(0);

  homeY = 0; homeZ = 0;
}

void home() // robot ve Home 
{
  home_YZ();
  home_X();
}



void run(int X, int Y, int Z) // cho 3 dc chạy đến vtri XYZ 
{
  Step_X.moveTo(X);
  Step_Y.moveTo(Y);
  Step_Z.moveTo(Z);
  while (Step_X.distanceToGo() != 0 or Step_Y.distanceToGo() != 0 or Step_Z.distanceToGo() != 0 )
  {
    Step_X.run();
    Step_Y.run();
    Step_Z.run();
  }
}

void chay_den_VT(int X, int Y, int Z,  int &dem_sl)
{
  Step_X.setMaxSpeed(300);
  Step_X.setAcceleration(400);
  Step_Y.setMaxSpeed(400);
  Step_Y.setAcceleration(400);
  Step_Z.setMaxSpeed(400);
  Step_Z.setAcceleration(600);
  if (vitri == 1)
  {
    run(-330, -1600, 500); //vi tri lay vat (x,z,y)

    time_vitri = millis();
    vitri = 2;
  }
  else if (vitri == 2)
  {
    if (millis() - time_vitri > 500)  //cho 0.5s qua vi tri hut vat
      vitri = 3;
  }
  else if (vitri == 3) //vi tri hut vat
  {
    run(-330, -1600, 650); //hut vat
    digitalWrite(motor_hut, HIGH);
    time_vitri = millis();
    vitri = 4;
  }
  else if (vitri == 4) //dua xuong hut va cho 0.5s sau do nang len
  {
    if (millis() - time_vitri > 500)
      vitri = 5;
  }
  else if (vitri == 5) //nang len
  {
    run(-330, -1300, 50); //nang len
    run(-330, -1300, 50);
    time_vitri = millis();
    vitri = 6;
  }
  else if (vitri == 6) //Nang len cho 0.5s sau do den vi tri tha
  {
    if (millis() - time_vitri > 500)
      vitri = 7;
  }
  else if (vitri == 7) //vi tri tha vat
  {
    run(X, Y, Z);
    digitalWrite(motor_hut, LOW);
    time_vitri = millis();
    vitri = 8;
  }
  else if (vitri == 8) //cho 2s
  {
    if (millis() - time_vitri > 2000)
    {
      vitri = 9;
    }
  }
  else if (vitri == 9) //robot quay về vtri home 
  {
    home();
    dem_sl = dem_sl + 1; // dem sluong sp 
    vitri = 1;
    KT_chay = 1;
  }
}

void hien_thi_SL(byte hang, byte cot1, byte cot2, byte cot3, unsigned int GT) // hàm đếm số lượng sp
{
  if (GT < 10)
  {
    lcd.setCursor(cot1, hang);
    lcd.print(" ");
    lcd.setCursor(cot2, hang);
    lcd.print(GT);
    lcd.setCursor(cot3, hang);
    lcd.print(" ");
  }
  else if (GT < 100)
  {
    lcd.setCursor(cot1, hang);
    lcd.print(" ");
    lcd.setCursor(cot2, hang);
    lcd.print(GT);
  }
  else
  {
    lcd.setCursor(cot1, hang);
    lcd.print(GT);
  }
}

void KTBT()
{
  if (digitalRead(nut_on) == 0) {   //hàm ktra nút nhấn RUN/STOP 
    delay(20);
    if (digitalRead(nut_on) == 0) {
      gt_nut_on = (gt_nut_on + 1) % 2;
      lcd.clear();
      while (digitalRead(nut_on) == 0);
    }
  }
}