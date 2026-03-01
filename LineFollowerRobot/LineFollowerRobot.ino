
#define IR_SENSOR_RIGHT 11
#define IR_SENSOR_LEFT 12
#define IR_SENSOR_MIDDLE 4
#define MOTOR_SPEED 170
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
bool middleIRSensorValue;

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
  pinMode(IR_SENSOR_MIDDLE, INPUT);
  rotateMotor(0,0);

  
  pinMode(trigPin, OUTPUT);  
  pinMode(echoPin, INPUT);
  Serial.begin(9600); 
 
  Serial.println("line follwing robot");

 

}
void loop()
{

  rightIRSensorValue = digitalRead(IR_SENSOR_RIGHT);
  leftIRSensorValue = digitalRead(IR_SENSOR_LEFT);
  middleIRSensorValue = digitalRead(IR_SENSOR_MIDDLE);
  
  if(dis()<15)
  {
      rotate180left();
      
      
  }
  else
  {
      
    
    if (rightIRSensorValue == LOW && leftIRSensorValue == LOW && middleIRSensorValue == HIGH)
    {
   
    rotateMotor(190, 190);
    
  
    }
  
    
    else if (rightIRSensorValue == HIGH && leftIRSensorValue == LOW && middleIRSensorValue == LOW)
    {
    
      while( true)
      {
        middleIRSensorValue = digitalRead(IR_SENSOR_MIDDLE);
       if(middleIRSensorValue == HIGH){
          break;
        }else
        {
          rotateMotor(-175, 175);
        }
        middleIRSensorValue = digitalRead(IR_SENSOR_MIDDLE);
        
      }        
                 
                      
                      
    }
     
    else if (rightIRSensorValue == LOW && leftIRSensorValue == HIGH && middleIRSensorValue == LOW)
    {

  
      while( true)
      {
        middleIRSensorValue = digitalRead(IR_SENSOR_MIDDLE);
       if(middleIRSensorValue == HIGH){
          break;
        }else
        {
          rotateMotor(175, -175);
        }
        middleIRSensorValue = digitalRead(IR_SENSOR_MIDDLE);
        
      }          
      
      }

   
    
    else if (rightIRSensorValue == LOW && leftIRSensorValue == LOW && middleIRSensorValue ==LOW)
    {
     while( true)
      {
        middleIRSensorValue = digitalRead(IR_SENSOR_MIDDLE);
        rightIRSensorValue = digitalRead(IR_SENSOR_RIGHT);
        leftIRSensorValue = digitalRead(IR_SENSOR_LEFT);
       if(middleIRSensorValue == HIGH ||leftIRSensorValue == HIGH ||rightIRSensorValue == HIGH){
          break;
        }else
        {
          rotateMotor(175, -175);
        }
       
        
      }          
      
    } 
  
    //If both the sensors detect black line, then stop 
    
   
    else
    { 
    
    rotateMotor(180, 180);
    
    }
  }

}




void rotate90right()
{
  stime = millis();
  while((millis()-stime)<20000)
  {
    rotateMotor(180, -180);
    
  }

}

void rotate90left()
{
  stime = millis();
   while((millis()-stime)<3000)
  {
    rotateMotor(-180, 180);
    
  }

}

void rotate180left()
{
  stime = millis();
   while((millis()-stime)<3000)
  {
    rotateMotor(180, -180);
    
  }

}
void rev(){
  while( true){
       rightIRSensor = digitalRead(IR_SENSOR_RIGHT);
       leftIRSensor = digitalRead(IR_SENSOR_LEFT);
       middleIRSensor = digitalRead(IR_SENSOR_MIDDLE);

       if(rightIRSensor == LOW && leftIRSensor== HIGH  && middleIRSensor==HIGH){
          rotate90left();
         break;
       }
       else if(rightIRSensor == HIGH && leftIRSensor == HIGH  && middleIRSensor ==LOW)
       {
         rotate90right();
         break;
       }
       
       else if (rightIRSensor == LOW && leftIRSensor == HIGH && middleIRSensor == LOW)
       {
   
          rotateMotor(200, -200);
    
  
       }
       else if (rightIRSensor == HIGH&& leftIRSensor == LOW && middleIRSensor == LOW)
       {
   
          rotateMotor(-200, 200);
    
  
       }               
                 
        else
        {
          rotateMotor(190, 190);
        }
        
      
   }          
}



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
