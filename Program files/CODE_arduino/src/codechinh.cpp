#include "thu_vien.h"

void setup()
{
  Serial.begin(9600);
  Serial2.begin(9600);

  Step_X.setEnablePin(38); // robot
  Step_X.setPinsInverted(false, false, true);
  Step_Y.setEnablePin(46);
  Step_Y.setPinsInverted(false, false, true);
  Step_Z.setEnablePin(52);
  Step_Z.setPinsInverted(false, false, true);
  Step_X.disableOutputs();
  Step_Y.disableOutputs();
  Step_Z.disableOutputs();

  pinMode(end_X, INPUT_PULLUP); // ctac hanh trinh
  pinMode(end_Y, INPUT_PULLUP);
  pinMode(end_Z, INPUT_PULLUP);

  pinMode(nut_on, INPUT_PULLUP); // nut nhan
  pinMode(CB_ong, INPUT); // cb co sp trong ống không
  pinMode(CB_vitri, INPUT); // cb vtri gấp vật
  pinMode(CB_hopden, INPUT); // cảm biến dừng cho camera thu ảnh


  pinMode(motor_hut, OUTPUT);
  pinMode(DC_bangtai, OUTPUT);
  digitalWrite(motor_hut, LOW);
  digitalWrite(DC_bangtai, LOW);

  servo_hop.attach(7); // dco servo
  servo_load.attach(8);

  servo_hop.write(0);
  servo_load.write(0);
  delay(1000);

  lcd.init(); lcd.backlight();
  lcd.setCursor(4, 1); // (cot hang)
  lcd.print("MO HINH");
  lcd.setCursor(1, 2); // (cot hang)
  lcd.print("PHAN LOAI SAN PHAM");


  Step_X.setMaxSpeed(300);
  Step_X.setAcceleration(400);
  Step_Y.setMaxSpeed(400);
  Step_Y.setAcceleration(400);
  Step_Z.setMaxSpeed(400);
  Step_Z.setAcceleration(600);

  home();

  //  Step_X.disableOutputs();
  //  Step_Y.disableOutputs();
  //  Step_Z.disableOutputs();

  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  scale.set_scale(calibration_factor);
  scale.tare();

  KT_chay = 1;
  lcd.clear();
}

void loop()
{
  KTBT();
  if (gt_nut_on == 1) //Nhan ON
  {
    lcdSoLuong(); // lcd chuyen sang đếm sluong sp
    gt_cb_ong = digitalRead(CB_ong); // ktra co vật ko
    if (gt_cb_ong == 0 && KT_chay == 1)
    {
      delay(400);
      servo_hop.write(180); // đẩy vật đến loadcell
      delay(2000);
      servo_hop.write(0);
      delay(1000);
      KT_chay = 2;
    }

    if (KT_chay == 2)
    {
      KL = scale.get_units(5); //doc KL loadcell 5 lần
      Serial.print("KL: "); Serial.println(KL);
      KT_chay = 3;
    }

    if (KT_chay == 3)
    {
      digitalWrite(DC_bangtai, HIGH);
      servo_load.write(180); // đẩy sp ra băng tải 
      delay(2000);
      servo_load.write(0);
      delay(1000);
      KT_chay = 4;
    }

    if (KT_chay == 4)
    {
      gt_cb_hopden = digitalRead(CB_hopden); // ktra vật đến vtri camera chua
      if (gt_cb_hopden == 1) //Khong co vat
      {
        digitalWrite(DC_bangtai, HIGH);
      }
      if (gt_cb_hopden == 0) //co Vat thi dung bang tai, doc mau
      {
        delay(600);
        digitalWrite(DC_bangtai, LOW);

        unsigned long startTime = millis();  // Lưu thời điểm bắt đầu
        unsigned long duration = 4000;       // 4 giây

        while (millis() - startTime < duration)
        {
          read_Color(); // doc mau
          delay(10);
        }
        indexColor = maxIndex(a, b, c, d);
        Serial.print("indexColor: "); Serial.println(indexColor);
        digitalWrite(DC_bangtai, HIGH);
        KT_chay = 5;
      }
    }

    if (KT_chay == 5)
    {
      gt_cb_vitri = digitalRead(CB_vitri); // ktra sp den vtri gấp vật chua 
      if (gt_cb_vitri == 0) //Neu co VAT
      {
        digitalWrite(DC_bangtai, LOW); // dung bang tai
        KT_chay = 6;
      }
      if (gt_cb_vitri == 1) //KHONG CO VAT
      {
        digitalWrite(DC_bangtai, HIGH);
      }
    }

    if (KT_chay == 6)
    {
      if (KL > 20 && indexColor == 0) // vang nang
      {
        chay_den_VT(-0, -1500, 1300, sl1);   //(x,z, y)     , y: cang lon robot ha cang thap  x = -0 gan vi tri home,  giảm dần x thì robot tiến về vị trí băng tải
 
      }

      if (KL > 20 && indexColor == 1) // do nang
      {
        chay_den_VT(-100, -1500, 1300, sl2);
      }

      if (KL > 20 && indexColor == 2) // xanh nang
      {
        chay_den_VT(-200, -1500, 1300, sl3);
      }

      if (KL < 20 && indexColor == 0) // vang nhe
      {
        chay_den_VT(-0, -1100, 1300, sl4);
      }

      if (KL < 20 && indexColor == 1) // do nhe
      {
        chay_den_VT(-100, -1100, 1300, sl5);
      }

      if (KL < 20 && indexColor == 2) // xanh nhe
      {
        chay_den_VT(-200, -1100, 1300, sl6);
      }

      if (indexColor == 3) // xanh nhe
      {
        digitalWrite(DC_bangtai, HIGH);
        delay(2000);
        digitalWrite(DC_bangtai, LOW);

        vitri = 1;
        KT_chay = 1;
      }


    }
  } else {
    KT_chay = 1;
    digitalWrite(DC_bangtai, LOW);
    digitalWrite(motor_hut, LOW);
    home();
    if (Serial2.available()) {

      KL = scale.get_units(5); //doc KL loadcell 5 lần
      lcd.setCursor(0, 0); // (cot hang)
      lcd.print("Khoi Luong:");
      lcd.print(KL);
      lcd.print("  ");

      lcd.setCursor(0, 2); // (cot hang)
      lcd.print("Mau Sac:");
      read_Color();
      indexColor = maxIndex(a, b, c, d);
      if (indexColor == 0)
        lcd.print("Yellow");
      if (indexColor == 1)
        lcd.print("Red   ");
      if (indexColor == 2)
        lcd.print("Blue  ");
      if (indexColor == 3)
        lcd.print("Diff  ");
    } else
    {
      lcd.setCursor(4, 1); // (cot hang)
      lcd.print("MO HINH");
      lcd.setCursor(1, 2); // (cot hang)
      lcd.print("PHAN LOAI SAN PHAM");
      delay(1000);
      lcd.clear();
    }

  }
}


void read_Color()
{
  if (Serial2.available()) {
    String data = Serial2.readStringUntil('\n');  // Đọc đến ký tự newline

    if (sscanf(data.c_str(), "%d-%d_%d+%d", &a, &b, &c, &d) == 4) {
      Serial.print("a: "); Serial.print(a);
      Serial.print(", b: "); Serial.print(b);
      Serial.print(", c: "); Serial.print(c);
      Serial.print(", d: "); Serial.println(d);
    } else {
      Serial.println("Lỗi định dạng!");
    }
  }
}


int maxIndex(int a, int b, int c, int d) {
  if (a >= b && a >= c && a >= d) return 0;
  if (b >= a && b >= c && b >= d) return 1;
  if (c >= a && c >= b && c >= d) return 2;
  return 3;
}



void lcdSoLuong()
{
  lcd.setCursor(7, 0); // (cot hang)
  lcd.print("Y");

  lcd.setCursor(10, 0); // (cot hang)
  lcd.print("R");

  lcd.setCursor(13, 0); // (cot hang)
  lcd.print("B");

  lcd.setCursor(0, 1); // (cot hang)
  lcd.print("Nang");

  lcd.setCursor(0, 2); // (cot hang)
  lcd.print("Nhe ");

  lcd.setCursor(7, 1); // (cot hang)
  lcd.print(sl1);
  lcd.setCursor(7, 2); // (cot hang)
  lcd.print(sl4);

  lcd.setCursor(10, 1); // (cot hang)
  lcd.print(sl2);
  lcd.setCursor(10, 2); // (cot hang)
  lcd.print(sl5);

  lcd.setCursor(13, 1); // (cot hang)
  lcd.print(sl3);
  lcd.setCursor(13, 2); // (cot hang)
  lcd.print(sl6);
}
