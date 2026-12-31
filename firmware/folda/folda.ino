#include <Servo.h>

//Variable declarations
Servo leftServo, sideServo, rightServo;
int leftServoPin, sideServoPin, rightServoPin;
int inPin1, inPin2;
int buttonShortState, buttonShirtState;
int buttonShortPin, buttonShirtPin;
//makes sure no other functions are allowed to overlap during operation.
bool debounce;

void setup() {
  //variable init

    debounce = false;

    //Servo pins
    leftServoPin = 8;
    sideServoPin = 9;
    rightServoPin = 10;

    //Button pins
    buttonShirtPin = 7;
    buttonShortPin = 6;

  //Attaching servos to pins
  leftServo.attach(leftServoPin);
  sideServo.attach(sideServoPin);
  rightServo.attach(rightServoPin);

  //Set pin modes
  //when LED is high, machine is ready to be used.
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(buttonShortPin, INPUT);
  pinMode(buttonShirtPin, INPUT);

  //setting servos to default position;
  resetServos();

  //Setup checkpoint
  Serial.begin(9600);
  Serial.println("setup done");
}

//resetServos: Resets servos back to their original position
void resetServos(){
  //Default positions: left at 0 deg, side at 135 deg, right at 135 deg
  if(leftServo.read() != 0 || sideServo.read() != 135 || rightServo.read() != 135){
    digitalWrite(LED_BUILTIN, LOW);
    leftServo.write(0);
    sideServo.write(135);
    rightServo.write(135);
    delay(1500);
    digitalWrite(LED_BUILTIN, HIGH);
  }
}

/**
fold: Function for moving a servo in order to fold
@param serv The servo that is to be activated
@param startAngle The angle that the servo starts at
@param endAngle The angle that the servo ends at
*/
void fold(Servo serv, int startAngle, int endAngle){
  serv.write(startAngle);
  delay(1500);
  serv.write(endAngle);
  delay(1500);
}

//foldShirt: Function/pattern for folding shirts
void foldShirt(){
  debounce = true;
  resetServos();
  fold(leftServo, 135, 0);
  fold(rightServo, 0, 135);
  fold(sideServo, 0, 135);

  resetServos();
  debounce = false;
}

//foldShort: Function for folding shorts
void foldShort(){
  debounce = true;
  delay(500);
  resetServos();
  fold(leftServo, 135, 0);
  resetServos();
  delay(500);
  debounce = false;
}

void loop() {


  Serial.println("Shorts in: " + digitalRead(buttonShortPin));

  //Check if shorts button was pressed
  if((digitalRead(buttonShortPin) == HIGH) && debounce == false){

    foldShort();
    Serial.println("shorts");
  }

  Serial.println("Shirts in: " + digitalRead(buttonShirtPin));

  //Check if shirts button was pressed
  if((digitalRead(buttonShirtPin) == HIGH) & debounce == false){
    foldShirt();
    Serial.println("shirts");
  }
}
