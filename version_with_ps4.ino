#include <PS4Controller.h>

int defaultSpeed = 195;
int defaultrot = 2;
int Speed1 = 120;
int Speed2 = 255;
int increasedSpeed = 245;
int currentSpeed = defaultSpeed;
int currentrot = defaultrot;
// Définition des broches pour les moteurs
int PWM = 2;
int DIR = 4;


int PWM1 = 19;
int DIR1 = 21;

void setup(){
    Serial.begin(115200);
    PS4.begin("d4:8a:fc:cf:9c:72");
    Serial.println("Ready.");
    
    // Configuration des broches pour le contrôle des moteurs
    pinMode(PWM, OUTPUT);
    pinMode(DIR, OUTPUT);

    pinMode(PWM1, OUTPUT);
    pinMode(DIR1, OUTPUT);
    

    digitalWrite(PWM, LOW);
    digitalWrite(DIR, LOW);

    digitalWrite(PWM1, LOW);
    digitalWrite(DIR1, LOW);

}

void loop() {
  if (!PS4.isConnected()) {
    Serial.println("PS4 not connected. Trying to reconnect...");
    PS4.end();
    delay(1000);
    PS4.begin("d4:8a:fc:cf:9c:72");
    delay(3000); // Wait a bit before retrying
    return;
  }

  else{

    // Handle speed and rotation first
    if (PS4.data.button.r2) currentrot = 4;
    else if (PS4.data.button.r1) currentrot = 3;
    else currentrot = defaultrot;

    // Handle speed adjustment
    if (PS4.data.button.l2) currentSpeed = Speed2;
    else if (PS4.data.button.l1) currentSpeed = Speed1;
    else currentSpeed = defaultSpeed;

    // Motion control
    if (PS4.data.button.up && PS4.data.button.square) {
      special_left();
    }
    else if (PS4.data.button.up && PS4.data.button.circle) {
      special_right();
    }
    else if (PS4.data.button.triangle) {
      special_left1();
    }
    else if (PS4.data.button.cross) {
      special_right1();
    }
    else if (PS4.data.button.up) {
      forward();
    }
    else if (PS4.data.button.down) {
      REV();
    }
    else if (PS4.data.button.right) {
      right();
    }
    else if (PS4.data.button.left) {
      left();
    }
    else {
      waitthere();
    }
  }
}
void forward() {

    digitalWrite(DIR,0);
    analogWrite(PWM, currentSpeed);  
    analogWrite(PWM1, currentSpeed);
    digitalWrite(DIR1, 1); 
}
void left() {

  digitalWrite(DIR, 1);
  analogWrite(PWM, currentSpeed);
  analogWrite(PWM1, currentSpeed);
  digitalWrite(DIR1, 1);
}

void special_left() {
  digitalWrite(DIR,0);
  analogWrite(PWM, currentSpeed/currentrot);  
  analogWrite(PWM1, currentSpeed);
  digitalWrite(DIR1, 1);
}
void special_left1() {
  digitalWrite(DIR,1);
  analogWrite(PWM, 0);  
  analogWrite(PWM1, currentSpeed);
  digitalWrite(DIR1, 1);
}

void right() {
  digitalWrite(DIR, 0);
  analogWrite(PWM, currentSpeed);
  analogWrite(PWM1, currentSpeed);
  digitalWrite(DIR1, 0);
}
void special_right() {
  digitalWrite(DIR,0 );
  analogWrite(PWM, currentSpeed);  
  analogWrite(PWM1, currentSpeed/currentrot);
  digitalWrite(DIR1, 1);

}

void special_right1() {
  digitalWrite(DIR, 0);
  analogWrite(PWM, currentSpeed);
  analogWrite(PWM1, 0);
  digitalWrite(DIR1, 0);
}

void REV() {
  digitalWrite(DIR, 1);
  analogWrite(PWM, currentSpeed);
  analogWrite(PWM1, currentSpeed);
  digitalWrite(DIR1, 0);
}
void waitthere() {
  digitalWrite(DIR, 0);
  analogWrite(PWM, 0);
  digitalWrite(DIR1, 0);
  analogWrite(PWM1, 0);
}