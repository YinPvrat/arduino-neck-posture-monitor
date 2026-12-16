# Arduino-Based Neck Posture Monitor

Built by [YinPvrat](https://github.com/YinPvrat) and [MatisChinchotipun](https://github.com/MatisChinchotipun) · March to May 2026

We built a neck posture monitor with an Arduino Uno and an MPU-6050 motion sensor. We wanted to let someone glance down without setting off the motor, so we added a two-second delay. If the forward tilt lasts that long, the motor vibrates for one second.

## How the alert works

The [Arduino sketch](NeckPostureMonitor/NeckPostureMonitor.ino) reads the sensor over I²C and uses the Z-axis acceleration to estimate tilt. It maps the raw range of `-17000` to `17000` onto a scale of `0` to `179`. The threshold depends on how the sensor is mounted. A reading of `65` is a value on that scale, not an angle in degrees.

| Sensor reading | Response |
| --- | --- |
| Above 65 | Reset the timer and turn off the output. |
| At or below 65 for less than two seconds | Wait for the next sample. |
| At or below 65 for at least two seconds | Trigger a one-second vibration, then restart the timer. |

The sketch waits 500 ms between readings and pauses sampling during each vibration.

## Running the sketch

1. Install **MPU6050 by Electronic Cats** in the Arduino IDE Library Manager. Version 1.4.4 includes I2Cdev.
2. Open `NeckPostureMonitor/NeckPostureMonitor.ino`, select Arduino Uno and click **Verify**.
3. The sketch expects an MPU-6050 on the I²C bus and a vibration motor driver controlled by A1. Check the driver and board pinout before uploading.
4. Open Serial Monitor at **9600 baud**. Look for `Connected`, then compare the `axis z` readings with the sensor upright and tilted. If the readings do not cross 65, check the mounting orientation before adjusting the threshold.

## Hardware notes

The original sketch calls `analogWrite(A1, 300)` through the variable `VM`. On the Uno R3, A1 is a digital on/off output in this setup. It cannot vary motor speed with PWM. The sketch uses a fixed one-second pulse.
