#include "Connection.h"
#include "ESC.h"
#include "ServoController.h"
#include "Laser.h"

// I2C
#define I2C_SDA 21
#define I2C_SCL 22

// Motor 1 (right wheel)
#define M1_DIR_PIN 19
#define M1_BRAKE_PIN 18
#define M1_PWM_PIN 23

// Motor 2 (left wheel)
#define M2_DIR_PIN 4
#define M2_BRAKE_PIN 16
#define M2_PWM_PIN 17

// Peripherals
#define SERVO_PIN 14
#define LASER_PIN 26

Connection connection;
ESC motor1(M1_DIR_PIN, M1_BRAKE_PIN, M1_PWM_PIN);
ESC motor2(M2_DIR_PIN, M2_BRAKE_PIN, M2_PWM_PIN);
ServoController servo(SERVO_PIN, 0.0f, 180.0f);
Laser laser(LASER_PIN);

void setup() {
  Serial.begin(115200);

  motor1.begin();
  motor2.begin();
  servo.begin();
  laser.begin();

  connection.begin(I2C_SDA, I2C_SCL);

  Serial.printf("[actuator] I2C slave ready at 0x%02X (SDA=%d SCL=%d)\n",
                CONN_I2C_ADDRESS, I2C_SDA, I2C_SCL);
}

void loop() {
  if (!connection.contractReceived()) {
    return;
  }

  if (connection.hasNewData()) {
    ActuatorData d = connection.getData();

    Serial.println("-------- new data --------");
    Serial.printf("  M1: dir=%d  brake=%d  speed=%.2f\n", d.m1_dir, d.m1_brake, d.m1_speed);
    Serial.printf("  M2: dir=%d  brake=%d  speed=%.2f\n", d.m2_dir, d.m2_brake, d.m2_speed);
    Serial.printf("  laser=%d  servo=%.1f deg\n", d.laser, d.servo);

    motor1.set(d.m1_dir, d.m1_brake, d.m1_speed);
    motor2.set(d.m2_dir, d.m2_brake, d.m2_speed);
    servo.setAngle(d.servo);
    laser.set(d.laser);

    Serial.println("  -> applied to pins");
  }
}
