#include <Arduino.h>
#include <Servo.h>

#define STEERING_PWM_PIN 0
#define THROTTLE_PWM_PIN 1

#define CALIBRATION 0

//create servo objects
Servo steering; 
Servo throttle;

int ledPin = 13;
int center = 95;
int right = 55;
int left = 130;

unsigned int steering_angle = center;
unsigned int throttle_angle = center; //equivalent servo angle
unsigned int filteredPercent = 0; //filtered percent for throttle

void setThrottle(unsigned int percent){
  percent = percent > 100 ? 100 : percent;
  filteredPercent = filteredPercent*0.6 + percent*2; //apply a low-pass filter to the percent
  throttle.writeMicroseconds(filteredPercent+1500);
}

void setup() 
{
  Serial.begin(1234); //according to function hover, baud rate is unused
  
  // steering.attach(STEERING_PWM_PIN);
  throttle.attach(THROTTLE_PWM_PIN);

  // steering.write(steering_angle);

  #if CALIBRATION 
  Serial.print("going to: ");
  Serial.println(90);
  throttle.write(90);
  
  Serial.print("num available: ");
  Serial.println(Serial.available());

  while(Serial.available() < 1){

  }

  Serial.print("going to: ");
  Serial.println(180);
  throttle.write(100);
  delay(50);
  throttle.write(110);
  delay(50);
  throttle.write(120);
  delay(50);
  throttle.write(130);
  delay(50);
  throttle.write(140);
  delay(50);
  throttle.write(150);
  delay(50);
  throttle.write(160);
  delay(50);
  throttle.write(170);
  delay(50);
  throttle.write(180);
  
  // while(Serial.available() < 2){

  // }

  // Serial.print("going to: ");
  // Serial.println(90);
  // throttle.write(90);
  
  while(Serial.available() < 2){

  }

  Serial.print("going to: ");
  Serial.println(0);
  throttle.write(170);
  delay(50);
  throttle.write(160);
  delay(50);
  throttle.write(150);
  delay(50);
  throttle.write(140);
  delay(50);
  throttle.write(130);
  delay(50);
  throttle.write(120);
  delay(50);
  throttle.write(110);
  delay(50);
  throttle.write(100);
  delay(50);
  throttle.write(90);
  delay(50);
  throttle.write(80);
  delay(50);
  throttle.write(70);
  delay(50);
  throttle.write(60);
  delay(50);
  throttle.write(50);
  delay(50);
  throttle.write(40);
  delay(50);
  throttle.write(30);
  delay(50);
  throttle.write(20);
  delay(50);
  throttle.write(10);
  delay(50);
  throttle.write(0);
  
  while(Serial.available() < 3){

  }

  #endif
  Serial.print("going to: ");
  Serial.println(90);
  throttle.write(90);
  
  Serial.println("Setup Finished");
    
}

elapsedMillis ddelay = 0;
unsigned int percent = 0; //throttle percent
void loop()
{
  percent++;
  percent = percent > 100 ? 0 : percent;
  setThrottle(percent); //set throttle to 50% for testing
  Serial.print("Throttle percent: ");
  Serial.println(percent);
  delay(200);
  // steering.write(steering_angle);
  
}

