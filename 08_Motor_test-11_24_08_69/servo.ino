/////////////////////// ฟังก์ชันเซฮร์โว //////////////////////////

void sv_knob1() {   ///แสดงผลค่าอาศาเซอโว 1  ขึ้น_ลง

  while (true) {
    int vr = analogRead(36);  // กำหนดตัวแปรจำนวนเต็มอ่านค่าอนาล็อกที่พอร์ต 7
    int nob = map(vr, 0, 4095, 0, 180);  // ทำการ map อัตราส่วนจากสัญญาณ analog 0-1023 เป็น 0-180
    set_oled_clear();    //เคลียหน้าจอ
    set_oled(0,0,"SV1 = ");
    set_oled(40,0,nob);
    
    //OLED.print("SV = ");  // พิมพ์คำว่า SV1 =
   // OLED.println(nob);  // นำค่า nob มาแสดงใน oled
    //OLED.display();  // เปิดฟังก์ชันแสดงผล
    servo(1,nob);  //delay(300);
    //sv1.write(nob);  // สั่งเซอร์โวมอเตอร์ให้หมุนไปตามค่าองศาที่ทำการ nob ไว้
    delay(30);  // หน่วงเวลา 0.05 วินาที

      }  //end while
      
  }


void sv_knob2() {   ///แสดงผลค่าอาศาเซอโว 2  กางเข้า_ออก

  while (true) {
    int vr = analogRead(36);  // กำหนดตัวแปรจำนวนเต็มอ่านค่าอนาล็อกที่พอร์ต 7
    int nob = map(vr, 0, 4095, 0, 180);  // ทำการ map อัตราส่วนจากสัญญาณ analog 0-1023 เป็น 0-180
    set_oled_clear();    //เคลียหน้าจอ
    set_oled(0,0,"SV2 = ");
    set_oled(40,0,nob);
    
    //OLED.print("SV = ");  // พิมพ์คำว่า SV1 =
   // OLED.println(nob);  // นำค่า nob มาแสดงใน oled
    //OLED.display();  // เปิดฟังก์ชันแสดงผล
    servo(2,nob);  //delay(300);
    //sv1.write(nob);  // สั่งเซอร์โวมอเตอร์ให้หมุนไปตามค่าองศาที่ทำการ nob ไว้
    delay(30);  // หน่วงเวลา 0.05 วินาที

      }  //end while
      
  }

/////////////////////// ฟังก์ชันเซฮร์โว //////////////////////////

void up() {
  servo(1,5);    //ค่าเดิม 180//
  //delay(500);    //delay(1000);
  unsigned long startTime = millis();
  while (millis() - startTime < 500) {
    // รอการทำงานของเซอร์โว
    //if (digitalRead(BUTTON_PIN) == 1) return;
  }
  
}  // เซอร์โวยก

void down() {
  servo(1,90);
  //sv1.write(34);      //ค่าเดิม98//
    unsigned long startTime = millis();
  while (millis() - startTime < 500) {
    // รอการทำงานของเซอร์โว
    //if (digitalRead(BUTTON_PIN) == 1) return;
  }  

}  // เซอร์โววาง

void down1() {
  servo(1,75);
  //sv1.write(34);      //ค่าเดิม98//
    unsigned long startTime = millis();
  while (millis() - startTime < 800) {
    // รอการทำงานของเซอร์โว
    //if (digitalRead(BUTTON_PIN) == 1) return;
  }  

}  // เซอร์โววาง

/////////////////////////////////
void keep() {   // คีบ

  ao();
  servo(2,42);
  //sv2.write(158);      //sv2.write(99);  158
  unsigned long startTime = millis();
  while (millis() - startTime < 500) {
    // รอการทำงานของเซอร์โว
    //if (digitalRead(BUTTON_PIN) == 1) return;
  }
  ao();
}
/////////////////////////////////
void kang() {   // กาง

  servo(2,80);
  //sv2.write(158);      //sv2.write(99);  158
  unsigned long startTime = millis();
  while (millis() - startTime < 500) {
    // รอการทำงานของเซอร์โว
    //if (digitalRead(BUTTON_PIN) == 1) return;
  }
}


void kang2() {   // กาง

  servo(2,42);
  //sv2.write(158);      //sv2.write(99);  158
  unsigned long startTime = millis();
  while (millis() - startTime < 900) {
    // รอการทำงานของเซอร์โว
    //if (digitalRead(BUTTON_PIN) == 1) return;
  }
}

/*
void Keep_Logic(int keep_mode){
  if (keep_mode == 1){
    // คีบ
      kang();
      down();
      keep();
      up();
    } else if (keep_mode == 2){
      // วาง
      delay(200);
      down();
      kang();
      up();
      keep();
      }

  }
*/

void wang_1(){
  down();
  kang();
  up();
  keep();
  
}

void Keep_Logic(int keep_mode, char YoN) {

  if (keep_mode == 1 && YoN == 'Y') {
    kang();
    down();
  }
  else if (keep_mode == 1 && YoN == 'N') {
    kang();
    down();
    keep();
    up();
  }
  else if (keep_mode == 2 && YoN != 'N')  {
    delay(200);
    down();
    kang();
    up();
    keep();
  }
}


  
