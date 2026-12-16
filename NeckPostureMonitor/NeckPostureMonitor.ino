#include <MPU6050.h>
#include <I2Cdev.h>
#include <Wire.h>

MPU6050 mpu;

int16_t ax, ay, az;
int16_t gx, gy, gz;
int valx, valy, valz;

int VM = A1;
unsigned long delayStart = 0;
bool delayRunning = false;

void setup() {
  pinMode(VM, OUTPUT);
  Wire.begin();
  Serial.begin(9600);

  Serial.println("Initialize MPU");
  mpu.initialize();
  Serial.println(mpu.testConnection() ? "Connected" : "Connection failed");
}

void loop() {
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  valx = map(ax, -17000, 17000, 0, 179);
  valy = map(ay, -17000, 17000, 0, 179);
  valz = map(az, -17000, 17000, 0, 179);

  Serial.print(" axis z = ");
  Serial.println(valz);
  

  //vibration
  if (valz <= 65) {
    if (!delayRunning) {
      delayStart = millis();
      delayRunning = true;
    } else {
      if ((millis() - delayStart) >= 2000) {
        analogWrite(VM, 300);
        delay(1000);
        digitalWrite(VM, LOW);
        delayStart = millis();
      }
    }
  } else {
    delayRunning = false;
    digitalWrite(VM, LOW);
  }
 //vibration

  delay(500);
}