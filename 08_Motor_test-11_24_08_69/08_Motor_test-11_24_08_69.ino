#include <NKP_ONE.h>   //เรียกใช้ชุดคำสั่งทั้งหมด
// #include <Servo.h>
#include <Wire.h>
#include <SPI.h>
int button = 15; /// กำหนดปุ่มกดสวิตซ์ขา 2
unsigned long previousMillis = 0;
unsigned long preMillis=0;
unsigned long currentMillis=0;
  int way = 0;
  int see=0;
  int port1 = 0;
  int port2 = 0;
  int port3 = 0;     //port กลาง
  int port4 = 0;
  int port5 = 0;   
  int port6 = 0;
  int port7 = 0;
  int port8 = 0;
  int ref1=0;
  int ref2=0;
  int ref3=0;        //port กลาง
  int ref4=0;
  int ref5=0; 
  int ref6=0;
  int ref7=0;
  int ref8=0;
  
/////////////////////////////////////////////////////////////////
void setup() {
  NKP_ONE();     //ประกาศใช้ชุดคำสั่ง
  IO15();       //รอจนกว่าจะกด SW1 เพื่อทำงาน


////////////////////////////////////////////////////////////////////
       
 

/////////////  For  test Program /////////////////////////////////////////

  //runfd(40,40);
  //delay(1500);
  //ao();
  //track_line();
  ///track_line();
  //R_TURN();
  //delay(500);
  //ao();
  
  
  
}

///////////////////////////////////////////////////////////////////////////////////

void loop() {

  //read_port_OLED();
  int sw = digitalRead(button);  delay(20);// ให้ sw อ่านค่า digital จากพอร์ต 2(button)
  menu_select();

  

}

void read_port()  {
  port1 = map((analogRead(A7)),0,4095,0,100);  // left  port
  port2 = map((analogRead(A5)),0,4095,0,100); 
  port3 = map((analogRead(A3)),0,4095,0,100);  // center port
  port4 = map((analogRead(A1)),0,4095,0,100);
  port5 = map((analogRead(A0)),0,4095,0,100);
  port6 = map((analogRead(A2)),0,4095,0,100);
  port7 = map((analogRead(A4)),0,4095,0,100);
  port8 = map((analogRead(A6)),0,4095,0,100); // JARB HAM
  ref1 = 65;
  ref2 = 50;
  ref3 = 61;
  ref4 = 59;
  ref5 = 51;
  ref6 = 66;
  ref7 = 58;
  ref8 = 45;
}

void read_port_OLED()  {  ///อ่านค่าเซนนเซอร์ แสดงผลที่จอ
  
  read_port();
  set_oled_clear();    //เคลียหน้าจอ
  set_oled(0,0,"port1= ");  //แสดงผลคำว่า "analogA0 = " ขึ้นที่หน้าจอ คอลัมที่ 0  บรรทัด ที่ 0
  set_oled(40,0,port1);  //แสดงผลค่าที่ได้รับจาก analog ช่องที่ A0 ขึ้นที่หน้าจอ คอลัมที่ 40  บรรทัด ที่ 0
  set_oled(0,8,"port2= ");  //แสดงผลคำว่า "analogA1 = " ขึ้นที่หน้าจอ คอลัมที่ 0  บรรทัด ที่ 10
  set_oled(40,8,port2);  
  set_oled(0,16,"port3= ");  set_oled(40,16,port3);  
  set_oled(0,24,"port4= ");  set_oled(40,24,port4);  
  
  set_oled(60,0,"port5= ");  set_oled(100,0,port5);  
  set_oled(60,8,"port6= ");  set_oled(100,8,port6);  
  set_oled(60,16,"port7= ");  set_oled(100,16,port7);  
  set_oled(60,24,"port8= ");  set_oled(100,24,port8);  
  
  delay(300);   

}
//////////////////////////////////////////////////////////////////////////////

void stopMotor(){
  runfd(0,0);
  }



void track_line(int input_lap) {
  int count = 0;
  
  while (1) {
    read_port();

    if ((port2 < ref2 && port3 < ref3) || (port3 < ref3 && port4 < ref4)) {
      count++;
      if (count < input_lap){
         runfd(0, 0);  delay(100);
         ao();
         break;
        }
    }
    else if (port3 < ref3) {
      runfd(51, 50);
    }
    else if (port2 < ref2) {
      runfd(40, 55);
    }
    else if (port4 < ref4) {
      runfd(55, 40);
    }
    else if (port1 < ref1) {
      runfd(35, 60);
    }
    else if (port5 < ref5) {
      runfd(60, 35);
    }
    /*
    else {
      ao();
      break;
    }

      */
  }
  /*
   ao();
   runfd(51, 50);  delay(100);  
   ao();
   */
}

/////////

void Line_Tracking(int input_lap) {
    int count = 0;
    bool is_line_detected = false;

    while (count < input_lap) {
        read_port();

        if ((port2 < ref2 && port3 < ref3) || (port3 < ref3 && port4 < ref4)) {
            if (!is_line_detected) {
                count++;
                is_line_detected = true;
            }
        } else {
            is_line_detected = false;
        }

        if (port3 < ref3) {
            runfd(51, 50);
        } else if (port2 < ref2) {
            runfd(40, 55);
        } else if (port4 < ref4) {
            runfd(55, 40);
        } else if (port1 < ref1) {
            runfd(35, 60);
        } else if (port5 < ref5) {
            runfd(60, 35);
        }
    }

    stopMotor();
    ao();
}

////////////////////////

void Line_Tracking2() {

    while (1) {
        read_port();

        if ((port2 < ref2 && port3 < ref3) || (port3 < ref3 && port4 < ref4)) {

        if (port3 < ref3) {
            runfd(51, 50);
        } else if (port2 < ref2) {
            runfd(40, 55);
        } else if (port4 < ref4) {
            runfd(55, 40);
        } else if (port1 < ref1) {
            runfd(35, 60);
        } else if (port5 < ref5) {
            runfd(60, 35);
        } else {
          ao();
          break;
          }
    }

    stopMotor();
    ao();
  }
}



//////////////////////////////////////////////////////////////////////////////////////

void testmotor()
{
        motor(1,52);   //สั่งมอเตอร์ 1 เดินหน้า ทำงานด้วยความเร็ว 50 % ของแบตเตอร์รี่
        motor(2,50);   //สั่งมอเตอร์ 2 เดินหน้า ทำงานด้วยความเร็ว 100 % ของแบตเตอร์รี่
        delay(800);    //หน่วงเวลา 1 วินาที
      
        motor(1,0);   motor(2,0);  
        delay(2000);
        
        //motor(1,-50);  //สั่งมอเตอร์ 1 ถอยหลัง ทำงานด้วยความเร็ว 100 % ของแบตเตอร์รี่
        //motor(2,-50);  //สั่งมอเตอร์ 2 ถอยหลัง ทำงานด้วยความเร็ว 50 % ของแบตเตอร์รี่
        //delay(500);   //หน่วงเวลา 1 วินาที 

}

void R_TURN()       // เลี้ยวขวา โดยตั้งเวลา
  {
        ao();
        motor(1, 35);    motor(2,-35);
        delay(160);
        
         do                    /// turn right when port 4 is white
            { read_port();
             motor(1,35);    motor(2,-35);
            }
          while  ( port4 > ref4 );
          
          motor(1, -35);    motor(2,35);
          delay(50);
          //while(port3 <= ref3) { motor(1, -50);    motor(2,50);  break;}
          //break;
             
       //delay(100);
       motor(1, 0);    motor(2,0);
       delay(200);
        
  }

void L_TURN()       // เลี้ยวซ้าย โดยตั้งเวลา
  {
       // ao();
       // motor(1,-52);   //สั่งมอเตอร์ 1 เดินหน้า ทำงานด้วยความเร็ว 50 % ของแบตเตอร์รี่
        //motor(2,50);   //สั่งมอเตอร์ 2 เดินหน้า ทำงานด้วยความเร็ว 100 % ของแบตเตอร์รี่
       // delay(300);    //หน่วงเวลา 1 วินาที
        ao();
        motor(1, -35);    motor(2,35);
        delay(160);
        
         do                    /// turn right when port 4 is white
            { read_port();
             motor(1, -35);    motor(2,35);
            }
          while  ( port2 > ref2 );
          
          motor(1, 35);    motor(2,-35);
          delay(50);
          //while(port3 <= ref3) { motor(1, -50);    motor(2,50);  break;}
          //break;
             
       //delay(100);
       motor(1, 0);    motor(2,0);
       delay(200);
        
  }
  
////////////////////////////////////////////////////////////////////////


void go_keep(int raya) ////วิ่งเข้าหากระป่่อง ได้ระยะแล้วหยุด  go to pick can
{
  ao();
    
    int dist = 0;
    //analog(A8)/30; /// วัดระยะ  cm
  

      while(1)
      {
        dist = analog(A8)/41; 
        if( dist > raya )    {  runfd(15,17);      }   //runfd(30,30);   binaryPID(20); 
        else if ( dist <= raya )  {     ao(); 
            motor(1,0);   motor(2,0); delay(100);
            break;  
        
        }
        
      }
    
    motor(1,0); motor(2,0); delay(100);  ao(); 

}



void ultra_test()
{
  ao();
    int dist = analog(A8)/41; /// วัดระยะ  cm
    int lap = 0;
    
        for (int x = 0; x < lap; x++){
          Serial.println(dist);  
          delay(500);
      }

}
///////////////////////////////////////////////////////////////////////////////////////

void runfd(int motor1,int motor2)  ///วิ่งตามเส้น วิ่งตรง ตามกำหนดความเร็วของแต่ละมอเตอร์
{
   int speeda  =  motor1;
   int speedb  = motor2;
     if(speeda < 0) {motor(1,-speeda);     // ถ้าความเร็วมอเตอร์น้อยกว่า 0 ให้หมุนกลับหลัง                   
                     motor(2, speedb);          //  มอเตอร์ซ้ายหมุนค่อนข้างช้า
                  
                    }
                     
     if(speedb < 0) { motor(2, -speedb);
                      motor(1, speeda);
                     
                     }

      else{
           motor(1, speeda);
           motor(2, speedb);
           
          }
          
}

/////////////////////////////////////////////////////////////////////////////////

void FF(int speeda, int speedb)  /// เดินตามเส้น ถึงแยกให้ข้ามเส้น
{    
     ////==============

    int hit = 0;                     // ตัวนับยืนยันสี่แยก
    unsigned long t0 = millis();     // กันหลุดลูป

    while (millis() - t0 < 3000)     // timeout 3 วินาที
    {
            read_port();
    
            /* ================= ตรวจสี่แยก ================= */
            bool isIntersection =  (port2 < ref2) && (port3 < ref3) || (port3 < ref3) && (port4 < ref4);
                                      
            if (isIntersection)
            {
                hit++;
            }
            else
            {
                hit = 0;
            }
    
            if (hit >= 1)                // เห็นดำติดกัน 1 รอบ
            {
                motor(1,0);    motor(2,0);
                delay(50);
    
                do                  
                      { read_port();
                        motor(1,30);    motor(2,30);
                      }
                    while  ( (port6 > ref6) && (port7 > ref7 ) );  
                ao();
                break;
            }
    
        ////================   
               
         if( (port2 > ref2 ) && (port3 <= ref3 ) && (port4 > ref4 ) )
            {
              motor(1,speeda);
              motor(2,speedb);
            }
         else if( (port1 <= ref1 || port2 <= ref2 ) && (port3 > ref3 ) )
            {
               motor(1,speeda-10);
               motor(2,speedb);
            }
         else if( (port3 > ref3) && (port4 <= ref4 || port5 <= ref5) )
            {
                motor(1,speeda);
                motor(2,speedb-10);
            }
        else if( (port3 > ref3) && (port4 > ref4) && (port2 > ref2) )
            {
                motor(1,speeda);
                motor(2,speedb-10);
                delay(100);
                ao();
            }
                    
     }  ///end while
       ao();  ao();

}

/////////////////////////////////////////////////////////////////////

void FR(int speeda, int speedb)   //  เดินตามเส้น ถึงแยกให้เเเเเเ เลี้ยวขวา
  {
    while(1)
     { read_port();  
        
     if( (port2 > ref2 ) && (port3 <= ref3 ) && (port4 > ref4 ) )
        {
          motor(1,speeda);
          motor(2,speedb);
        }
     else if( (port1 <= ref1 || port2 <= ref2 ) && (port3 > ref3 ) )
        {
           motor(1,speeda-10);
           motor(2,speedb);
        }
     else if( (port3 > ref3) && (port4 <= ref4 || port5 <= ref5) )
        {
            motor(1,speeda);
            motor(2,speedb-10);
        }
    else if( (port3 > ref3) && (port4 > ref4) && (port2 > ref2) )
        {
            motor(1,speeda);
            motor(2,speedb-10);
            delay(100);
            ao();
        }
        
      else if( (port3 < ref3)  && (port2 < ref2 ) || (port3 < ref3)  && (port4 < ref4 ) )
        {
                //motor(1, 50);    motor(2,50);
               // delay(30); 
                motor(1, 0);    motor(2,0);
                delay(100);  ao();
                
                do                  ///ขณะพอร์ต4 เจอสีขาวใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใใไไไไไใใใใใใใใใใใใใใใใ ให้หมุุุุุุนขวา
                  { read_port();
                    motor(1,25);    motor(2,25);
                  }
                while  ( (port6 > ref6) && (port7 > ref7 ) );   
                
                ao();
               
                break;
            }

     }
       ao();  ao();
          
          do                    /// turn right when port 4 is white
            { read_port();
             motor(1, 50);    motor(2,-50);
            }
          while  ( port4 > ref4 );
          
          motor(1, -50);    motor(2,50);
          delay(50);
          //while(port3 <= ref3) { motor(1, -50);    motor(2,50);  break;}
          //break;
             
       //delay(100);
       motor(1, 0);    motor(2,0);
       delay(200);
 
     }

//////////////////////////////

void FR2(int speeda, int speedb, int action)
{
    while (1)
    {
        read_port();

        if ((port2 > ref2) && (port3 <= ref3) && (port4 > ref4))
        {
            motor(1, speeda);
            motor(2, speedb);
        }
        else if ((port1 <= ref1 || port2 <= ref2) && (port3 > ref3))
        {
            motor(1, speeda - 10);
            motor(2, speedb);
        }
        else if ((port3 > ref3) && (port4 <= ref4 || port5 <= ref5))
        {
            motor(1, speeda);
            motor(2, speedb - 10);
        }
        else if ((port3 > ref3) && (port4 > ref4) && (port2 > ref2))
        {
            motor(1, speeda);
            motor(2, speedb - 10);
            delay(100);
            ao();
        }
        else if (((port3 < ref3) && (port2 < ref2)) ||
                 ((port3 < ref3) && (port4 < ref4)))
        {
            motor(1, 0);
            motor(2, 0);
            delay(100);
            ao();
            break;   // found junction
        }
    }

    ao();
    delay(100);

    if (action == 1)
    {
        // TURN RIGHT
        do {
            read_port();
            motor(1, 50);
            motor(2, -50);
        } while (port4 > ref4);
    }
    else if (action == 2)
    {
        // TURN LEFT
        do {
            read_port();
            motor(1, -50);
            motor(2, 50);
        } while (port2 > ref2);
    }

    motor(1, 0);
    motor(2, 0);
    delay(200);
}




//////////////////////////////////////////////////////////////////////////
