void Arr_Turn(char dir)
{
    int dir_t = 30;

    ao();
    delay(5);

    runfd(30, 30);
    delay(dir_t);
    ao();
    delay(5);

    if(dir == 'L')
    {
        L_TURN();
    }
    else if(dir == 'R')
    {
        R_TURN();
    }

    ao();
    delay(10);
}

int blackB = false;
int whiteB = false;

void Kan_Sensor_Check() {
  int sideCount = 0;
  
  ao();
  read_port();
  
  if (port8 < ref8 ) {
    Serial.println("BLACK");
    
  } else {
    Serial.println("WHITE");
    
  }
}


void V1_Programs(){
  const int Speed_value = 45;

  //setup servo
  up();
  keep();
  /////////////
  /*
  
  runfd(40,40);
  delay(250);
  ao();
  stopmidle_car(Speed_value,3);
  ao();
  ao();
  Keep_Logic(1,'Y');
  ao();
  delay(150);
  go_keep(2);
  keep();
  up();
  ao();
  runfd(30,30);  delay(100); ao();
   Arr_Turn('L');
   stopmidle_car(Speed_value,2);
   ao();
   Arr_Turn('L');
   stopmidle_car(Speed_value,4);
   ao();
   runfd(30,30);  delay(100); ao();
   down();
   kang();
   up();
   keep();
   up();
   ao();
   motor(1,-15);  motor(2,-17); delay(250); ao();
   backword();
   ao();
   motor(1,-15);  motor(2,-17); delay(250); ao();
   backword();
   ao();
   Arr_Turn('L');


   
   ao();
   stopmidle_car(Speed_value,1);
   Arr_Turn('L');
   stopmidle_car(Speed_value,2);
   Arr_Turn('R');
   ao();
   stopmidle_car(Speed_value,1);
   ao();
   Arr_Turn('L');
   ao();
   Keep_Logic(1,'Y');
   ao();
   go_keep(2);
   keep();
   up();
  ao();
  runfd(30,30);  delay(100); ao();
   Arr_Turn('L');
   stopmidle_car(Speed_value,1);
   ao();
   Arr_Turn('L');
   stopmidle_car(Speed_value,4);
   ao();
   runfd(30,30);  delay(100); ao();
   down();
   kang();
   up();
   keep();
   up();
   ao();
   motor(1,-15);  motor(2,-17); delay(250); ao();
   backword();
   ao();
   motor(1,-15);  motor(2,-17); delay(250); ao();
   backword();
   ao();
   Arr_Turn('L');

   
   stopmidle_car(Speed_value,1);
   Arr_Turn('L');
   stopmidle_car(Speed_value,2);
   ao();
   Keep_Logic(1,'Y');
   ao();
   go_keep(2);
   keep();
   up();
  ao();
  runfd(30,30);  delay(100); ao();
   Arr_Turn('L');
   stopmidle_car(Speed_value,2);
   ao();
   Arr_Turn('L');
   runToIntersection(Speed_value,4);
   ao();
   down();
   kang();
   up();
   keep();
   up();
   ao();
   motor(1,-15);  motor(2,-17); delay(250); ao();
   backword();
   Arr_Turn('L');

   
   ao();
   stopmidle_car(Speed_value,2);
   Arr_Turn('L');
   stopmidle_car(Speed_value,2);
   ao();
   Keep_Logic(1,'Y');
   ao();
   go_keep(2);
   keep();
   up();
   ao();
   runfd(30,30);  delay(100); ao();
   Arr_Turn('L');
   stopmidle_car(Speed_value,1);
   ao();
   Arr_Turn('L');
   runToIntersection(Speed_value,4);
   ao();
   down();
   kang();
   up();
   keep();
   up();
   ao();
   motor(1,-15);  motor(2,-17); delay(250); ao();
   backword();
   Arr_Turn('L');
   */
  
  // OtHeR SiDe
  /*
  motor(1,-15);  motor(2,-17); delay(200); ao(); // ตั้งหุ่น
  backword();
  */

  ao();
  stopmidle_car(Speed_value,4);
  ao();
  Arr_Turn('L');
  ao();
  stopmidle_car(Speed_value,2);
  ao();
  Arr_Turn('L');
  ao();
  stopmidle_car(Speed_value,2);
  ao();
  Arr_Turn('R');
  Keep_Logic(1,'Y');
  go_keep(2);
  keep();
  up();
  ao();
  motor(1,-15);  motor(2,-17); delay(100); ao(); // ตั้งหุ่น
  backword();
  ao();
  Arr_Turn('R');
  ao();
  stopmidle_car(Speed_value,2);
  ao();
  Arr_Turn('R');
  ao();
  stopmidle_car(Speed_value,3);
  ao();
  Arr_Turn('R');
  stopmidle_car(Speed_value,1);
  ao();
  Arr_Turn('L');
  stopmidle_car(Speed_value,1);
  ao();
   runfd(30,30);  delay(100); ao();
   wang_1();
   ao();
   motor(1,-15);  motor(2,-17); delay(250); ao();
   backword();
   ao();
   motor(1,-15);  motor(2,-17); delay(250); ao();
   backword();
   ao();
   Arr_Turn('L');
  
  } // End V1 Programs


void Start_programs(){ // Test programs
  V1_Programs();
  //stopmidle_car(50,4);
}


void program1()
{
    
    for (int x=1; x>=1; x++)
    {
    read_port_OLED();
                      }
                      
}

void program2() // f t p g
{
    //testmotor();
    //ultra_test();
   while (1){
    Kan_Sensor_Check();
    delay(500);
    }
  
}

void program3()
{

//Arr_Turn('L');

 ao();

stopmidle_car(40,3);
ao();
L_TURN();
ao(); ao();
stopmidle_car(40,3);


  
}

void program4()
{
 //Arr_Turn('R');
 //runfd(50,50);

kang();
keep();





/*

kang();
go_keep(2);
ao();                 // เทสวิ่งคีบกระป๋องผ่านเเล้้ว
keep();  motor(1,0); motor(2,0); delay(100);

*/
  
}

void program5() 
{

 stopmidle_car(40,3);
 kang();
 keep();

  

}

void program6()
{
      sv_knob1(); //อ่านค่า servo 1 ขึ้น_ลง และแสดงผลทางจอ 

  
}

void program7()
{
    sv_knob2();     // อ่านค่าเซอโว2 กางเข้า_ออก และแสดงผลทางจอ 

  
}

void program8()
{
    /////test keep and kang servo
    ao();
   // runToIntersection(50,2);
  testmotor();
  
}

void program9()
{ 
  ao();  ao(); 
  /*
  for (int x=1; x<=1; x++)
    {
        FF(50, 50);
    
        }
    */
      stopmidle_car(70,3);
      ao();
      L_TURN();
      stopmidle_car(70,2);
      ao();
      L_TURN();
      
      //runToIntersection(50,2);
      //FF(51,50);
     // L_TURN();
  
}

void program10()
{

  
  //  ///  วิ่งตามเส้นเจอเส้นขวางแล้วหยุด   จับบเส้นดีมาก มีีีีส่ายบ้างเล็กน้อย แต่ก็โอเค
   ao();
   kang();
   down();
   //runToIntersection(40,3);
   stopmidle_car(40,3);
  // motor(2,-50);
  // delay(50);
   motor(1,0);  motor(2,0); delay(150);
   stopMotor();
   delay(500);
   go_keep(3);
   keep();
   up();
   motor(1,0);  motor(2,0); delay(150);
  // runfd(30,30);  delay(100); ao();
   
   L_TURN();
   ///stopmidle_car(40,2);
   //runToIntersection(50,2);
   motor(1,0);  motor(2,0); delay(150);
   stopmidle_car(40,2);
   motor(1,0);  motor(2,0); delay(100);
   //runfd(30,30);  delay(200); ao();    // เดินตรงไป ให้เเเเเเเเเ เซน เซอรื์ล้อหลังอยู่กลางเส้น
   L_TURN();
   //runToIntersection(40,4);
   stopmidle_car(40,4);
   motor(1,0);  motor(2,0); delay(150);
   down();
   kang();
   kang();
   up();
   ao();
   motor(1,-77);  motor(2,-79); delay(150); ao();
   //backword();
   L_TURN();
   stopmidle_car(40,2);
   L_TURN();
   stopmidle_car(40,2);
   motor(1,0);  motor(2,0); delay(150);
   kang();
   down();
   go_keep(3);
   keep();

}
