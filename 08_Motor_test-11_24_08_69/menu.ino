void menu_select()
{  ao();
    int sw = digitalRead(button);  delay(20);// ให้ sw อ่านค่า digital จากพอร์ต 2(button)
  int nob = analogRead(36);  // ให้ nob เทียบเท่าค่า A7
  int menu = map(nob, 0, 4095, 0, 10);  // เทียบอัตราส่วนของพอร์ต A7 จาก 0-1023 เพื่อทำเป็นเมนู 0-12

  //OLED.clearDisplay();  // ล้างค่าหน้าจอ
  set_oled_clear();    //เคลียหน้าจอ
  set_oled(30,0,"MENU T1 ROBOT");
  set_oled(60,10,menu);

  //set_oled(100,0,nob);
  //OLED.setTextColor(WHITE, BLACK);  //สีอักษรเป็นสีขาว ,พื้นหลังดำ
  //OLED.setCursor(0, 0);  // เซตตำแหน่ง 0,0
  //OLED.setTextSize(2);  // เซตขนาดอักษรมีขนาดเป็น 2
 // OLED.print("   ");  // วรรค 
  //OLED.println(menu);  // แสดงค่า Menu ที่ได้จากการ map nob ให้เหลือ 0-12
  //OLED.setTextSize(1);  // เซตขนาดอักษรมีขนาดเป็น 2
  //OLED.println("  KruRo");  // พิมพ์คำว่า kruro
 // OLED.print("  ");  // วรรค
  //OLED.print(nob);  // แสดงค่าที่อ่านได้จาก nob หรือ 
  //OLED.println(" Robot");  // พิมพ์คำว่า Robot
  //OLED.display();

      if (sw == 0) {    /// if (sw == 1) {
      set_oled_clear();  
    switch (menu) {
      case 1: 
      program1();
      break;
      
      case 2: 
      program2(); 
      break;
      
      case 3: 
      program3();
      break;
      
      case 4: 
      program4(); 
      break;
      
      case 5: 
      Start_programs();
      break;
      
      case 6: 
      program6(); 
      break;
      
      case 7: 
      program7(); 
      break;
      
      case 8: 
      program8();
      break;
      
      case 9: 
      program9(); 
      break;
      
      case 10: 
      program10(); 
      break;
     
    }
  }
}
