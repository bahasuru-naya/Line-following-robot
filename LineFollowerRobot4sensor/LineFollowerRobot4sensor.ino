
#define IR_SENSOR_RIGHT 4
#define IR_SENSOR_LEFT 13
#define IR_SENSOR_MIDDLE_R 11
#define IR_SENSOR_MIDDLE_L 12
#define MOTOR_SPEED 200
#define echoPin 2
#define trigPin 3

int mospeed =75;
unsigned long stime;
bool r =0;

//Right motor
int enableRightMotor=6;
int rightMotorPin1=7;
int rightMotorPin2=8;

//Left motor
int enableLeftMotor=5;
int leftMotorPin1=9;
int leftMotorPin2=10;

long duration;
int distance;
bool rightIRSensorValue;
bool leftIRSensorValue;
bool middleIRSensorValue_r;
bool middleIRSensorValue_l;

bool rightIRSensor;
bool leftIRSensor;
bool middleIRSensor;

void setup()
{
  //The problem with TT gear motors is that, at very low pwm value it does not even rotate.
  //If we increase the PWM value then it rotates faster and our robot is not controlled in that speed and goes out of line.
  //For that we need to increase the frequency of analogWrite.
  //Below line is important to change the frequency of PWM signal on pin D5 and D6
  //Because of this, motor runs in controlled manner (lower speed) at high PWM value.
  //This sets frequecny as 7812.5 hz.
  TCCR0B = TCCR0B & B11111000 | B00000010 ;
  
  // put your setup code here, to run once:
  pinMode(enableRightMotor, OUTPUT);
  pinMode(rightMotorPin1, OUTPUT);
  pinMode(rightMotorPin2, OUTPUT);
  
  pinMode(enableLeftMotor, OUTPUT);
  pinMode(leftMotorPin1, OUTPUT);
  pinMode(leftMotorPin2, OUTPUT);

  pinMode(IR_SENSOR_RIGHT, INPUT);
  pinMode(IR_SENSOR_LEFT, INPUT);
  pinMode(IR_SENSOR_MIDDLE_R, INPUT);
  pinMode(IR_SENSOR_MIDDLE_L, INPUT);
  rotateMotor(0,0);

  
  pinMode(trigPin, OUTPUT);  
  pinMode(echoPin, INPUT);
 

 

}
void loop()
{

  //rightIRSensorValue = digitalRead(IR_SENSOR_RIGHT);
  //leftIRSensorValue = digitalRead(IR_SENSOR_LEFT);
  middleIRSensorValue_r = digitalRead(IR_SENSOR_MIDDLE_R);
  middleIRSensorValue_l  = digitalRead(IR_SENSOR_MIDDLE_L);
  
  if(dis()<10)
  {
      rotateMotor(-190, -190);
  }
  else
  {
      
   if (middleIRSensorValue_r == LOW && middleIRSensorValue_l == LOW)
  {
    rotateMotor(200, 200);
  }
  //If right sensor detects black line, then turn right
  else if ( middleIRSensorValue_r  == HIGH &&  middleIRSensorValue_l == LOW )
  {
      rotateMotor(0, -180); 
  }
  //If left sensor detects black line, then turn left  
  else if ( middleIRSensorValue_r  == LOW &&  middleIRSensorValue_l == HIGH )
  {
      rotateMotor(-180, 0); 
  } 
  
 
  //If both the sensors detect black line, then stop 
  else if ( middleIRSensorValue_r  == HIGH &&  middleIRSensorValue_l == HIGH )
  {
     rotateMotor(200, 200);
  }


   
    else
    { 
    
        rotateMotor(200, 200);
    
    }
  }

}

void search()

{
  stime = millis();
  while(true){
  if((millis()-stime)<500)
  {
    rotateMotor(190, -190);
  }
  else if((millis()-stime)>=500 && (millis()-stime)<1500)
  {
    rotateMotor(-190, 190);
  }
  else if((millis()-stime)>=1500 && (millis()-stime)<2150)
  {
    rotateMotor(190, -190);
  }
  else if((millis()-stime)>=2150){
    delay(10);
    
    break;
  }
  }
}

/*void rev(){
  while( true){
       rightIRSensor = digitalRead(IR_SENSOR_RIGHT);
       leftIRSensor = digitalRead(IR_SENSOR_LEFT);
       middleIRSensor_r = digitalRead(IR_SENSOR_MIDDLE_R);
       middleIRSensor_l = digitalRead(IR_SENSOR_MIDDLE_L);

       if(rightIRSensor == LOW && leftIRSensor== HIGH  && middleIRSensor==HIGH){
         break;
       }
       else if(rightIRSensor == HIGH && leftIRSensor == LOW  && middleIRSensor ==HIGH)
       {
         break;
       }
       
       else if (rightIRSensor == LOW && leftIRSensor == LOW && middleIRSensor == HIGH)
       {
   
          rotateMotor(-200, -200);
    
  
       }
       else if (rightIRSensor == LOW && leftIRSensor == LOW && middleIRSensor == LOW)
       {
   
          rotateMotor(-200, -200);
    
  
       }
  
          //If right sensor detects black line, then turn right
       else if (rightIRSensor == HIGH && leftIRSensor == LOW && middleIRSensor == LOW )
       {
    
         
          rotateMotor(190, -190);
          
        
                    
            
              
       }
          //If left sensor detects black line, then turn left  
       else if (rightIRSensor == LOW && leftIRSensor == HIGH && middleIRSensor == LOW)
       {

  
          
          rotateMotor(-190, 190);
          
                 
      
        }
        else
        {
          rotateMotor(0, 0);
        }
        
      
   }          
}

*/

int dis()
{
   digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  // Sets the trigPin HIGH (ACTIVE) for 10 microseconds
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  // Reads the echoPin, returns the sound wave travel time in microseconds
  duration = pulseIn(echoPin, HIGH);
  // Calculating the distance
  distance = duration * 0.034 / 2; // Speed of sound wave divided by 2 (go and back)
  // Displays the distance on the Serial Monitor
  Serial.print("distance: ");
  Serial.print(distance);
  Serial.println(" cm");
  return distance;
}


void rotateMotor(int rightMotorSpeed, int leftMotorSpeed)
{
  
  if (rightMotorSpeed < 0)
  {
    digitalWrite(rightMotorPin1,LOW);
    digitalWrite(rightMotorPin2,HIGH);    
  }
  else if (rightMotorSpeed > 0)
  {
    digitalWrite(rightMotorPin1,HIGH);
    digitalWrite(rightMotorPin2,LOW);      
  }
  else
  {
    digitalWrite(rightMotorPin1,LOW);
    digitalWrite(rightMotorPin2,LOW);      
  }

  if (leftMotorSpeed < 0)
  {
    digitalWrite(leftMotorPin1,LOW);
    digitalWrite(leftMotorPin2,HIGH);    
  }
  else if (leftMotorSpeed > 0)
  {
    digitalWrite(leftMotorPin1,HIGH);
    digitalWrite(leftMotorPin2,LOW);      
  }
  else 
  {
    digitalWrite(leftMotorPin1,LOW);
    digitalWrite(leftMotorPin2,LOW);      
  }
  analogWrite(enableRightMotor, abs(rightMotorSpeed));
  analogWrite(enableLeftMotor, abs(leftMotorSpeed));    
}
