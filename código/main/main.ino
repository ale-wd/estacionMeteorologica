#include <stdio.h>

#include "Adafruit_BMP085.h"

uint8_t transform_uv_uv(uint32_t read);
uint8_t transform_uv_lum(uint32_t read);
uint8_t transform_lum(uint32_t read);
uint8_t transform_temp(uint32_t read);
uint8_t transform_press(uint32_t read);

const uint8_t verbose = 1;

const uint8_t PRESION_SCL = A5;
const uint8_t PRESION_SDA = A4;
const uint8_t UV_UV = A1;
const uint8_t UV_LUM = A2;
const uint8_t LUM = A0;
const uint8_t PWM0 = 3;
const uint8_t PWM1 = 5;
const uint8_t PWM2 = 6;
const uint8_t PWM3 = 9;
const uint8_t PWM4 = 10;
const uint8_t PWM5 = 11;

uint64_t nextScanTime = 0;
uint64_t scanPeriod_ms = 500;
Adafruit_BMP085 bmp;

void setup() {
  pinMode(LUM, INPUT);
  pinMode(UV_LUM, INPUT);
  pinMode(UV_UV, INPUT);

  pinMode(PWM0, OUTPUT);
  pinMode(PWM1, OUTPUT);
  pinMode(PWM2, OUTPUT);
  pinMode(PWM3, OUTPUT);
  pinMode(PWM4, OUTPUT);
  pinMode(PWM5, OUTPUT);
  Serial.begin(9600);

  if(!bmp.begin()){
    Serial.println("Falla al conectar con el sensor de presión (BMP180)");
    while(1){
      ;
    }
  }
}

void loop() {
  uint64_t currentTime;

  const uint32_t lum_read = analogRead(LUM);
  const uint32_t uv_lum_read = analogRead(UV_LUM);
  const uint32_t uv_uv_read = analogRead(UV_UV);
  const uint32_t press_read = bmp.readPressure();
  const uint32_t temp_read = (uint32_t)bmp.readTemperature();

  const uint8_t lum_pwm = transform_lum(lum_read);
  const uint8_t uv_lum_pwm = transform_uv_lum(uv_lum_read);
  const uint8_t uv_uv_pwm = transform_uv_uv(uv_uv_read);
  const uint8_t press_pwm = transform_press(press_read);
  const uint8_t temp_pwm = transform_temp(temp_read);

  if (verbose == 2){
  Serial.print("Luminosidad = ");
  Serial.print(lum_read);
  Serial.print(" --> PWM = ");
  Serial.println(lum_pwm);
  
  Serial.print("Luminosidad (sensor UV) = ");
  Serial.print(uv_lum_read);
  Serial.print(" --> PWM = ");
  Serial.println(uv_lum_pwm);

  Serial.print("UV = ");
  Serial.print(uv_uv_read);
  Serial.print(" --> PWM = ");
  Serial.println(uv_uv_pwm);

  Serial.print("Presión = ");
  Serial.print(press_read);
  Serial.print(" [Pa] --> PWM = ");
  Serial.println(press_pwm);

  Serial.print("Temperatura = ");
  Serial.print(temp_read);
  Serial.print(" [°C] --> PWM = ");
  Serial.println(temp_pwm);
  }

  if (verbose == 1){
    Serial.print("Luminosidad:");
    Serial.print(lum_pwm);
    Serial.print(",");
    Serial.print("Luminosidad(UV):");
    Serial.print(uv_lum_pwm);
    Serial.print(",");
    Serial.print("UV:");
    Serial.print(uv_uv_pwm);
    Serial.print(",");
    Serial.print("Temperatura:");
    Serial.print(temp_pwm);
    Serial.print(",");
    Serial.print("Presión:");
    Serial.println(press_pwm);
  }

  analogWrite(PWM0, lum_pwm);
  analogWrite(PWM1, uv_lum_pwm);
  analogWrite(PWM2, uv_uv_pwm);
  analogWrite(PWM3, press_pwm);
  analogWrite(PWM4, temp_pwm);

  do {
    currentTime = millis();
  } while (currentTime < nextScanTime);
  nextScanTime = currentTime + scanPeriod_ms;
}

uint8_t transform_uv_uv(const uint32_t read){
  const uint32_t a_mul = 1;
  const uint32_t a_div = -208;
  const int32_t b = 0;
  const uint8_t val = min(a_mul*read/a_div + b, 255);
  return val;
}

uint8_t transform_lum(const uint32_t read){
  const uint32_t a_mul = 1;
  const uint32_t a_div = 4;
  const int32_t b = 0;
  const uint8_t val = min(a_mul*read/a_div + b, 255);
  return val;
}

uint8_t transform_uv_lum(const uint32_t read){
  const uint32_t a_mul = 1;
  const uint32_t a_div = 2;
  const int32_t b = 0;
  const uint8_t val = min(a_mul*read/a_div + b, 255);
  return val;
}

uint8_t transform_temp(const uint32_t read){
  const uint32_t a_mul = 1;
  const uint32_t a_div = 1;
  const int32_t b = 0;
  const uint8_t val = min(a_mul*read/a_div + b, 255);
  return val;
}

uint8_t transform_press(const uint32_t read){
  const uint32_t a_mul = 10;
  const uint32_t a_div = 1000;
  const int32_t b = -940;
  const uint8_t val = min(a_mul*read/a_div + b, 255);
  return val;
}