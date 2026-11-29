int motorRightA = 3;    //Right Motor-clockwise
int motorRightB = 5;   //Right Motor-anticlockwise
int motorLeftA = 6;    //Left Motor-clockwise
int motorLeftB = 9;    //Left Motor-clockwise
char bt = 0;       //Bluetooth Control
void setup()
{
  pinMode(motorRightA, OUTPUT);
  pinMode(motorRightB, OUTPUT);
  pinMode(motorRightB, OUTPUT);
  pinMode(motorLeftB, OUTPUT);
  Serial.begin(9600);
}
void loop(){
  control();
}

// All the Controls of the Soccer Bot
void control() {
  
  float power, speed1,speed2;
  if (Serial.available() > 0)
  {
    bt = Serial.read();

    
    if (bt == '0')
    {
      power = 0;
    }
    else if (bt == '1')
    {
      power = 1;
    }
    else if (bt == '2')
    {
      power = 2;
    }
    else if (bt == '3')
    {
      power = 3;
    }
    else if (bt == '4')
    {
      power = 4;
    }
    else if (bt == '5')
    {
      power = 5;
    }
    else if (bt == '6')
    {
      power = 6;
    }
    else if (bt == '7')
    {
      power = 7;
    }
    else if (bt == '8')
    {
      power = 8;
    }
    else if (bt == '9')
    {
      power = 9;
    }
    else if (bt == 'q')
    {
      power = 10;
    }

    speed1 = map(power, 0, 10, 0, 255);
    speed2 = map(power, 0, 10, 0, 255);


    if (bt == 'F')       //move forwards
    {
      analogWrite(motorRightA, speed1);
      analogWrite(motorLeftA, speed2);
      analogWrite(motorRightB,0);
      analogWrite(motorLeftB,0);
    }
    
    else if (bt == 'S')     //stop!
    {
      analogWrite(motorRightA, 0);
      analogWrite(motorRightB, 0);
      analogWrite(motorLeftA, 0);
      analogWrite(motorLeftB, 0);
    }
    else if (bt == 'R')    //right
    {
      analogWrite(motorRightA, 0);
      analogWrite(motorRightB, 0);
     analogWrite(motorLeftA, speed1);
      analogWrite(motorLeftB, 0);
    }
    else if (bt == 'L')     //left
    {
      analogWrite(motorRightA, speed1);
      analogWrite(motorRightB, 0);
      analogWrite(motorLeftA, 0);
      analogWrite(motorLeftB, 0);
    }
    else if (bt == 'I')    //forward right
    {
      analogWrite(motorRightA, speed1);
      analogWrite(motorRightB, 0);
      analogWrite(motorLeftA, 0);
      analogWrite(motorLeftB, speed2);
    }
    else if (bt == 'G')    //forward left
    {
      analogWrite(motorRightA, 0);
      analogWrite(motorRightB, speed1);
      analogWrite(motorLeftA, speed2);
      analogWrite(motorLeftB, 0);
    }
    else if (bt == 'B')       //move backwards
    {
      analogWrite(motorRightB, speed1);
      analogWrite(motorLeftB, speed2);
      analogWrite(motorRightA,0);
      analogWrite(motorLeftA,0);
      
    }
  }
}  
