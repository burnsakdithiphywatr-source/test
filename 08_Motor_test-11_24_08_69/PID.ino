int weight[5] = {-2,-1,0,1,2};
int lastError = 0;
bool allowSearchLine = true;   // เปิด/ปิด การหมุนหาเส้น

bool isIntersection()
{
  return ( (port1 < ref1 && port2 < ref2)  ||  (port4 < ref4 && port5 < ref5) );  //return (port6 < ref6) && (port7 < ref7);     return (port2 < ref2 && port3 < ref3) || (port3 < ref3 && port4 < ref4) || (port1 < ref1 && port2 < ref2)  ||  (port4 < ref4 && port5 < ref5);  
}

void binaryPID(int baseSpeed)
{
  int s[5];
  int sum=0, count=0;

  read_port();

  s[0] = (port1 < ref1);
  s[1] = (port2 < ref2);
  s[2] = (port3 < ref3);
  s[3] = (port4 < ref4);
  s[4] = (port5 < ref5);

  for(int i=0;i<5;i++)
    if(s[i]) { sum += weight[i]; count++; }

  int error = (count==0)? lastError : sum;
  int correction = error * 7;   // Kp เดียว พอแล้ว  int correction = error * 18;   // Kp เดียว พอแล้ว

  motor(1, (baseSpeed+1) + correction);   //motor(1, (baseSpeed+1) - correction);
  motor(2, baseSpeed );   //motor(2, baseSpeed + correction);

  lastError = error;
}

void runToIntersection(int speed,int hit_input)
{
  int hit = 0;
  bool lastState = false;

  while (1)
  {
    binaryPID(speed);

    bool now = isIntersection();

    if (now && !lastState)
    {
      hit++;
    }

    lastState = now;

    if (hit == hit_input)     //if (hit >= hit_input)
    {
      ao();
      delay(20);
      break;
    }
  }
}



/////////////////////วัดค่าแสง auto //////////////////////////////////////////
int minVal[7];
int maxVal[7];
int refVal[7];

void autoCalibrate()
{
  for(int i=0;i<7;i++)
  {
    minVal[i] = 1023;   //minVal[i] = 1023;
    maxVal[i] = 0;
  }

  unsigned long t0 = millis();

  while(millis() - t0 < 2500)   // 2.5 วินาที
  {
    read_port2();

    int v[7] = {port1,port2,port3,port4,port5,port6,port7};

    for(int i=0;i<7;i++)
    {
      if(v[i] < minVal[i]) minVal[i] = v[i];
      if(v[i] > maxVal[i]) maxVal[i] = v[i];
    }

    // ขยับรถช้า ๆ เพื่อเก็บค่าครบ
    motor(1,20);
    motor(2,20);
  }

  ao();

  // ตั้ง threshold
  for(int i=0;i<7;i++)
  {
    refVal[i] = (minVal[i] + maxVal[i]) / 2;
  }
}

void read_port2()  {
  port1 = map((analogRead(A7)),0,4095,0,1023);  // left  port
  port2 = map((analogRead(A5)),0,4095,0,1023); 
  port3 = map((analogRead(A3)),0,4095,0,1023);  // center port
  port4 = map((analogRead(A1)),0,4095,0,1023);
  port5 = map((analogRead(A0)),0,4095,0,1023);
  port6 = map((analogRead(A2)),0,4095,0,1023);
  port7 = map((analogRead(A4)),0,4095,0,1023);
  port8 = map((analogRead(A8)),0,4095,0,1023);
  ref1 = 450;
  ref2 = 450;
  ref3 = 450;
  ref4 = 450;
  ref5 = 450;
  ref6 = 450;
  ref7 = 450;
  ref8 = 450;
}

/*
void stopmidle_car(int speed2,int hit_input)   ///วิ่งแทรกเส้น เจอเส้นขวางหรืือ ทางแยกจะหยุดที่กลางหุ่นหรือล้อหลัง trackline stop on cross way at midle or center car
{
      int hit = 0;
  bool lastState = false;

  while (1)
  {
    binaryPID(speed2);

    bool now = isIntersection();

    if (now && !lastState)
    {
      hit++;
    }

    lastState = now;

    if (hit == hit_input)     //if (hit >= hit_input)
    {
      ao();
      delay(50);
                         
            break;
      
      }
    
  }    //end while

    ao();  ao(); 
          unsigned long t1 = millis();     // กันหลุดลูป
          while (millis() - t1 < 600)     // timeout 
             // while(1)
              {
                read_port();
                if(port6 > ref6 && port7 > ref7 )    {  runfd(30,30);  }   //runfd(30,30);  binaryPID(20); 
                else if ( port6 <= ref6 || port7 <= ref7)  {     ao();  break;  }
                
              }
     ao();
}  // end stopmidle_car
*/

  void stopmidle_car(int speed2,int hit_input)   ///วิ่งแทรกเส้น เจอเส้นขวางหรืือ ทางแยกจะหยุดที่กลางหุ่นหรือล้อหลัง trackline stop on cross way at midle or center car
  {
    int hit = 0;
    bool lastState = false;
    unsigned long lastHitTime = 0;
    int speedFast = speed2;
    int speedSlow = 30;

while (1)
{
    bool now = isIntersection();

    // ถ้าเจอแยกให้วิ่งช้าลง
    int speed = now ? speedSlow : speedFast;
    binaryPID(speed);

    // นับจำนวนแยก
    if (now && !lastState && (millis() - lastHitTime > 140))
    {
        hit++;
        lastHitTime = millis();

        if (hit >= hit_input)
        {
            ao();
            delay(50);
            break;
        }
    }

    lastState = now;
}


// หลังจากนับแยกครบแล้ว
ao();

unsigned long t1 = millis();     // กันหลุดลูป

while (millis() - t1 < 600)
{
    read_port();

    if (port6 > ref6 && port7 > ref7)
    {
        runfd(30, 27);
    }
    else if (port6 <= ref6 && port7 > ref7)
    {
        motor(1, 35);
        motor(2, 10);
    }
    else if (port6 > ref6 && port7 <= ref7)
    {
        motor(1, 10);
        motor(2, 35);
    }
    else
    {
        ao();
        break;
    }
}

ao();

// end stopmidle_car
    
  /*
    while (1)
    {
      //binaryPID(speed2);
      int speed2 = isIntersection() ? speedSlow : speedFast;
      binaryPID(speed2);
  
      bool now = isIntersection();
  
      if (now && !lastState && ( millis() - lastHitTime > 140))  //now && !lastState  ,  lastHitTime > 200
      {
             hit++;
             lastHitTime = millis();
             
        
          if (hit >= hit_input)     //if (hit >= hit_input)
                {
                  ao();
                  delay(50);
                                     
                        break;
                  
                  }
              
      }
  
  
      lastState = now;
    }    //end while
  
      ao();  ao(); 
            unsigned long t1 = millis();     // กันหลุดลูป
            while (millis() - t1 < 600)     // timeout 
               // while(1)
                {
                  
                    read_port();
                  if(port6 > ref6 && port7 > ref7 )    {  runfd(30,25);  }   //runfd(30,30);  binaryPID(20); 
                  else if ( port6 <= ref6 || port7 <= ref7)  {     ao();  break;  }
                  
                  
                 
                  if(port6 > ref6 && port7 > ref7)
                    {
                        runfd(30,27);
                    }
                    else if(port6 <= ref6 && port7 > ref7)
                    {
                        motor(1,35);
                        motor(2,10);
                    }
                    else if(port6 > ref6 && port7 <= ref7)
                    {
                        motor(1,10);
                        motor(2,35);
                    }
                    else
                    {
                        ao();
                        break;
                    }

                    ao();
                    break;
                    
                  
                  read_port();
                  if(port6 > ref6 && port7 > ref7 )    {  runfd(30,27);  }   //runfd(30,30);  binaryPID(20); 
                  else if ( port6 <= ref6 || port7 <= ref7)  {     ao();  break;  }
                 */
                }
       ao();
  }  // end stopmidle_car
  
  void backword()  /// ถอยหลัง โดยใช้ เซนเซอร์ 6 or 7 หยุดเมื่อเจอดำ
  {
    ao();   
            unsigned long t1 = millis();     // กันหลุดลูป
            while (millis() - t1 < 1200)     // timeout 
               // while(1)
                {
                  read_port();
                  if( (port6 > ref6) && (port7 > ref7 ) )    { motor(1,-15);  motor(2,-17);   }   //runfd(30,30);  binaryPID(20);binaryPID(20);
                  else if ( port6 <= ref6 || port7 <= ref7)  {     ao();  break;  }
                  
                }
       ao();
  
  }   

/*
int weight[5] = {-2,-1,0,1,2};
int lastError = 0;
bool allowSearchLine = true;   // เปิด/ปิด การหมุนหาเส้น

bool isIntersection()
{
  return ( (port1 < ref1 && port2 < ref2)  ||  (port4 < ref4 && port5 < ref5) );  //return (port6 < ref6) && (port7 < ref7); 
}

void binaryPID(int baseSpeed)
{
  int s[5];
  int sum=0, count=0;

  read_port();

  s[0] = (port1 < ref1);
  s[1] = (port2 < ref2);
  s[2] = (port3 < ref3);
  s[3] = (port4 < ref4);
  s[4] = (port5 < ref5);

  for(int i=0;i<5;i++)
    if(s[i]) { sum += weight[i]; count++; }

  int error = (count==0)? lastError : sum;
  int correction = error * 7;   // Kp เดียว พอแล้ว  int correction = error * 18;   // Kp เดียว พอแล้ว

  motor(1, (baseSpeed+1) + correction);   //motor(1, (baseSpeed+1) - correction);
  motor(2, baseSpeed );   //motor(2, baseSpeed + correction);

  lastError = error;
}

/* // Kru Supon version
void runToIntersection(int speed,int hit_input)
{
  int hit = 0;
  bool lastState = false;

  while (1)
  {
    binaryPID(speed);

    bool now = isIntersection();

    if (now && !lastState)
    {
      hit++;
    }

    lastState = now;

    if (hit == hit_input)     //if (hit >= hit_input)
    {
      ao();
      delay(20);
      break;
    }
  }
}

/////////////

void runToIntersection(int speedFast, int hit_input)
{
  int hit = 0;

  bool lastState = false;
  bool counted = false;

  unsigned long detectStart = 0;

  const unsigned long minDetectTime = 15;

  while (hit < hit_input)
  {
    bool now = isIntersection();
    binaryPID(speedFast);
    if (now && !lastState)
    {
      detectStart = millis();
      counted = false;
    }
    if (now && !counted && (millis() - detectStart >= minDetectTime))
    {
      hit++;
      counted = true;
    }

    if (!now)
    {
      counted = false;
    }
    lastState = now;
  }
  ao();
}



////////////


/////////////////////วัดค่าแสง auto //////////////////////////////////////////
int minVal[7];
int maxVal[7];
int refVal[7];

void autoCalibrate()
{
  for(int i=0;i<7;i++)
  {
    minVal[i] = 1023;   //minVal[i] = 1023;
    maxVal[i] = 0;
  }

  unsigned long t0 = millis();

  while(millis() - t0 < 2500)   // 2.5 วินาที
  {
    read_port2();

    int v[7] = {port1,port2,port3,port4,port5,port6,port7};

    for(int i=0;i<7;i++)
    {
      if(v[i] < minVal[i]) minVal[i] = v[i];
      if(v[i] > maxVal[i]) maxVal[i] = v[i];
    }

    // ขยับรถช้า ๆ เพื่อเก็บค่าครบ
    motor(1,20);
    motor(2,20);
  }

  ao();

  // ตั้ง threshold
  for(int i=0;i<7;i++)
  {
    refVal[i] = (minVal[i] + maxVal[i]) / 2;
  }
}

void read_port2()  {
  port1 = map((analogRead(A7)),0,4095,0,1023);  // left  port
  port2 = map((analogRead(A5)),0,4095,0,1023); 
  port3 = map((analogRead(A3)),0,4095,0,1023);  // center port
  port4 = map((analogRead(A1)),0,4095,0,1023);
  port5 = map((analogRead(A0)),0,4095,0,1023);
  port6 = map((analogRead(A2)),0,4095,0,1023);
  port7 = map((analogRead(A4)),0,4095,0,1023);
  port8 = map((analogRead(A8)),0,4095,0,1023);
  ref1 = 450;
  ref2 = 450;
  ref3 = 450;
  ref4 = 450;
  ref5 = 450;
  ref6 = 450;
  ref7 = 450;
  ref8 = 450;
}
 // Kru Supon version
void stopmidle_car(int speed2,int hit_input)   ///วิ่งแทรกเส้น เจอเส้นขวางหรืือ ทางแยกจะหยุดที่กลางหุ่นหรือล้อหลัง trackline stop on cross way at midle or center car
{
  int hit = 0;
  bool lastState = false;
  unsigned long lastHitTime = 0;
  int speedFast = speed2;
  int speedSlow = 30;

  while (1)
  {
    //binaryPID(speed2);
    int speed2 = isIntersection() ? speedSlow : speedFast;
    binaryPID(speed2);

    bool now = isIntersection();

    if (now && !lastState && ( millis() - lastHitTime > 140))  //now && !lastState  ,  lastHitTime > 200
    {
           hit++;
           lastHitTime = millis();
           
      
        if (hit >= hit_input)     //if (hit >= hit_input)
              {
                ao();
                delay(50);
                                   
                      break;
                
                }
            
    }


    lastState = now;
  }    //end while

    ao();  ao(); 
          unsigned long t1 = millis();     // กันหลุดลูป
          while (millis() - t1 < 600)     // timeout 
             // while(1)
              {
                read_port();
                if(port6 > ref6 && port7 > ref7 )    {  runfd(30,25);  }   //runfd(30,30);  binaryPID(20); 
                else if ( port6 <= ref6 || port7 <= ref7)  {     ao();  break;  }
                
              }
     ao();
}  // end stopmidle_car


////////////

/*
void stopmidle_car(int speedFast, int hit_input)
{
  int hit = 0;

  bool lastState = false;
  bool counted = false;

  unsigned long detectStart = 0;

  const int speedSlow = 30;
  const unsigned long minDetectTime =   120;

  while (hit < hit_input)
  {
    bool now = isIntersection();
    binaryPID(now ? speedSlow : speedFast);
    if (now && !lastState)
    {
      detectStart = millis();
      counted = false;
    }
    if (now && !counted && (millis() - detectStart >= minDetectTime))
    {
      hit++;
      counted = true;

      if (hit == hit_input)     //if (hit >= hit_input)
              {
                ao();
                delay(50);
                                   
                      break;
                
                }
    }
    if (!now)
    {
      counted = false;
    }
    

    lastState = now;
  }
  ao();
  unsigned long t1 = millis();
  while (millis() - t1 < 600)
  {
    read_port();

    if (port6 > ref6 && port7 > ref7)
    {
      runfd(30, 25);
    }
    else
    {
      ao();
      break;
    }
  }

  ao();
}



///////////


void backword()  /// ถอยหลัง โดยใช้ เซนเซอร์ 6 or 7 หยุดเมื่อเจอดำ
{
  ao();   
          unsigned long t1 = millis();     // กันหลุดลูป
          while (millis() - t1 < 1200)     // timeout 
             // while(1)
              {
                read_port();
                if( (port6 > ref6) && (port7 > ref7 ) )    { motor(1,-15);  motor(2,-17);   }   //runfd(30,30);  binaryPID(20);binaryPID(20);
                else if ( port6 <= ref6 || port7 <= ref7)  {     ao();  break;  }
                
              }
     ao();

}   

*/
