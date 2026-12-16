#include <Servo.h>

Servo upservo, hservo, lservo, rservo;

void setup() {
  upservo.attach(9); 
  hservo.attach(6); 
  lservo.attach(5); 
  rservo.attach(3); 

  digitalWrite(1, HIGH);
  digitalWrite(2, HIGH);
  digitalWrite(7, HIGH);
  digitalWrite(8, HIGH);

  setInitialPos();
  Serial.begin(9600); 
}

// 초기 위치 설정 함수
void setInitialPos() {
  upservo.write(93);
  hservo.write(90);
  lservo.write(86);
  rservo.write(102);
}

void loop() {
  // 재질 명령 1바이트 수신
  if (Serial.available() > 0) {
    char data = Serial.read();

    if (data == 'E') { // 1번 PE
      
      lservo.write(41);
      hservo.write(30);
      delay(250);

      upservo.write(168);
      delay(1000);
      upservo.write(93);
      delay(500);
      hservo.write(90);
      setInitialPos();
       
      delay(250);
    } 
    else if (data == 'T') { // 2번 PET
      
      hservo.write(30);
      delay(250);

      upservo.write(168);
      delay(1000);
      upservo.write(93);
      delay(500);
      hservo.write(90);
      setInitialPos();

      delay(250);
    } 
    else if (data == 'P') { // 3번 PP
      
      rservo.write(102);
      hservo.write(150);
      delay(250);

      upservo.write(15);
      delay(1000);
      upservo.write(93);
      delay(500);
      hservo.write(90);
      setInitialPos();

      delay(250);
    } 
    else if (data == 'S') { // 4번 PS
      
      rservo.write(150);
      hservo.write(150);
      delay(250);

      upservo.write(15);
      delay(1000);
      upservo.write(93);
      delay(500);
      hservo.write(90);
      setInitialPos();

      delay(250);
    }
    
    // 동작 중 추가로 수신한 명령은 폐기
    while(Serial.available() > 0) Serial.read();
  }
}