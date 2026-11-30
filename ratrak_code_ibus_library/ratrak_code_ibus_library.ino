#include <IBusBM.h>

#define motorL_1 2 // first motor 1 pin
#define motorL_2 4 // first motor 2 pin
#define motorL_PWM 3 // first motor PWM
#define motorR_1 6 // second motoe 1 pin
#define motorR_2 7 // second motoe 2 pin
#define motorR_PWM 5 // second motor PWM

IBusBM IBUS;

void setup() {
  IBUS.begin(Serial);
  pinMode(motorL_1, OUTPUT);
  pinMode(motorR_1, OUTPUT);
  pinMode(motorL_2, OUTPUT);
  pinMode(motorR_2, OUTPUT);
  pinMode(motorL_PWM, OUTPUT);
  pinMode(motorR_PWM, OUTPUT);
}

void loop() {
  int ch1 = IBUS.readChannel(0); // channel 1 rotation lef-right
  int ch2 = IBUS.readChannel(1); // channel 2 moving forward-backward
  int ch3 = IBUS.readChannel(2); // channel 3 throttle
  ch3 = constrain(map(ch3, 990, 1990, 0, 255), 0, 255); // transform throttle to normal
  //ch1 to vector
  if (ch1 < 1323){
    ch1 = -1;
  }
  else if(ch1 > 1657){
    ch1 = 1;
  }
  else{
    ch1 = 0;
  }
  //ch2 to vector
  if (ch2 < 1323){
    ch2 = -1;
  }
  else if (ch2 > 1657){
    ch2 = 1;
  }
  else{
    ch2 = 0;
  }
  int LMRS = constrain(ch3 + (ch1 * 100), 0, 255); // left motor rotation speed
  int RMRS = constrain(ch3 - (ch1 * 100), 0, 255);// right motor rotation speed
  if(ch3<10){
    LMRS = 0;
    RMRS = 0;
  }
  if (ch2 == -1){ // backward
    digitalWrite(motorL_1, LOW);
    digitalWrite(motorL_2, HIGH);
    analogWrite(motorL_PWM, LMRS);

    digitalWrite(motorR_1, HIGH);
    digitalWrite(motorR_2, LOW);
    analogWrite(motorR_PWM, RMRS);
  }
  else if(ch2 == 1){ // forward
    digitalWrite(motorL_1, HIGH);
    digitalWrite(motorL_2, LOW);
    analogWrite(motorL_PWM, LMRS);

    digitalWrite(motorR_1, LOW);
    digitalWrite(motorR_2, HIGH);
    analogWrite(motorR_PWM, RMRS);
  }
  else{ // stand still
    digitalWrite(motorL_1, LOW);
    digitalWrite(motorL_2, LOW);
    analogWrite(motorL_PWM, 0);

    digitalWrite(motorR_2, LOW);
    digitalWrite(motorR_1, LOW);
    analogWrite(motorR_PWM, 0);
  }
}
