#include <VL53L0X.h>
#include <Wire.h>

// Motor pins
#define DIR_A 6
#define DIR_B 8
#define PWM_A 9
#define PWM_B 5

// LEDs
#define LED_1 11
#define LED_2 12

// Line sensors
#define ADC_SENSOR_LEFT A0
#define ADC_SENSOR_RIGHT A1
#define ADC_SENSOR_BACK A6

// VL53L0X XSHUT pins
#define XSHUT_L A3
#define XSHUT_R 0
#define XSHUT_L_B 1
#define XSHUT_R_B A2

VL53L0X sensorLeft;
VL53L0X sensorRight;
VL53L0X sensorLeftBack;
VL53L0X sensorRightBack;

bool lineSensorStates[3];
bool distanceSensorStates[4];

float filteredLeft = 0;
float filteredRight = 0;
float filteredBack = 0;
const float alpha = 0.9;


void setup() {
  // Motor pins
  pinMode(DIR_A, OUTPUT);
  pinMode(DIR_B, OUTPUT);
  pinMode(PWM_A, OUTPUT);
  pinMode(PWM_B, OUTPUT);

  // LED pins
  pinMode(LED_1, OUTPUT);
  pinMode(LED_2, OUTPUT);

  // VL53L0X setup
  pinMode(XSHUT_L, OUTPUT);
  pinMode(XSHUT_R, OUTPUT);
  pinMode(XSHUT_L_B, OUTPUT);
  pinMode(XSHUT_R_B, OUTPUT);

  // Shutdown all sensors
  digitalWrite(XSHUT_L, LOW);
  digitalWrite(XSHUT_R, LOW);
  digitalWrite(XSHUT_L_B, LOW);
  digitalWrite(XSHUT_R_B, LOW);
  delay(10);

  // Enable left sensor and set address
  digitalWrite(XSHUT_L, HIGH);
  delay(10);
  Wire.begin();
  sensorLeft.init();
  sensorLeft.setAddress(0x30);
  sensorLeft.startContinuous();

  // Enable right sensor and set address
  digitalWrite(XSHUT_R, HIGH);
  delay(10);
  sensorRight.init();
  sensorRight.setAddress(0x31);
  sensorRight.startContinuous();

  // Enable left back sensor and set address
  digitalWrite(XSHUT_L_B, HIGH);
  delay(10);
  sensorLeftBack.init();
  sensorLeftBack.setAddress(0x32);
  sensorLeftBack.startContinuous();

  // Enable right back sensor and set address
  digitalWrite(XSHUT_R_B, HIGH);
  delay(10);
  sensorRightBack.init();
  sensorRightBack.setAddress(0x33);
  sensorRightBack.startContinuous();
}

void setMotorsSpeed(int speedLeft, int speedRight) {
  digitalWrite(DIR_A, speedLeft > 0);
  digitalWrite(DIR_B, speedRight < 0);

  speedLeft = abs(speedLeft);
  speedRight = abs(speedRight);

  speedLeft = constrain(speedLeft, 0, 255);
  speedRight = constrain(speedRight, 0, 255);

  analogWrite(PWM_A, speedLeft);
  analogWrite(PWM_B, speedRight);
}

void getLineSensors() {
  int rawLeft = analogRead(ADC_SENSOR_LEFT);
  int rawRight = analogRead(ADC_SENSOR_RIGHT);
  int rawBack = analogRead(ADC_SENSOR_BACK);

  // Exponential filter
  filteredLeft = alpha * rawLeft + (1 - alpha) * filteredLeft;
  filteredRight = alpha * rawRight + (1 - alpha) * filteredRight;
  filteredBack = alpha * rawBack + (1 - alpha) * filteredBack;

  int threshold = 1000;
  int threshold_back = 75;

  lineSensorStates[0] = filteredLeft < threshold;
  lineSensorStates[1] = filteredRight < threshold;
  lineSensorStates[2] = filteredBack < threshold_back;
}


void getDistanceSensors() {
  int threshold_close = 10;
  int threshold_far = 100;
  uint16_t val0 = sensorLeft.readRangeContinuousMillimeters();
  uint16_t val1 = sensorRight.readRangeContinuousMillimeters();
  uint16_t val2 = sensorLeftBack.readRangeContinuousMillimeters();
  uint16_t val3 = sensorRightBack.readRangeContinuousMillimeters();

  distanceSensorStates[0] = (threshold_close < val0) && (val0 < threshold_far);
  distanceSensorStates[1] = (threshold_close < val1) && (val1 < threshold_far);
  distanceSensorStates[2] = (threshold_close < val2) && (val2 < threshold_far);
  distanceSensorStates[3] = (threshold_close < val3) && (val3 < threshold_far);
}

void loop() {

}
