# Arduino-Based Neck Posture Monitor

# Arduino-Based Neck Posture Monitor

Built by [YinPvrat](https://github.com/YinPvrat) and [MatisChinchotipun](https://github.com/MatisChinchotipun) · March to May 2026

We built this monitor with an Arduino Uno and an MPU-6050 motion sensor. We wanted to ignore quick glances down, so we set a two-second timer. If you keep your head tilted forward that long, the motor vibrates for one second.

## How the alert works

The [Arduino sketch](NeckPostureMonitor/NeckPostureMonitor.ino) reads the MPU-6050 over I²C and uses Z-axis acceleration to estimate tilt. It maps raw readings from `-17000` to `17000` onto a scale of `0` to `179`.

For the way we mounted the sensor, we used `65` as the cutoff. That's a reading on our scale, not a neck angle of 65 degrees.

| Z-axis reading | What the monitor does |
| --- | --- |
| Above 65 | Turns off the motor and resets the timer. |
| 65 or below for less than two seconds | Keeps the timer running and waits for the next reading. |
| 65 or below for at least two seconds | Vibrates for one second, then restarts the timer. |

The Arduino waits 500 ms between readings and pauses sampling while the motor vibrates.

## Running the sketch

1. In the Arduino IDE Library Manager, install **MPU6050 by Electronic Cats**. Version 1.4.4 includes I2Cdev.
2. Open `NeckPostureMonitor/NeckPostureMonitor.ino`, select **Arduino Uno** and click **Verify**.
3. Before uploading, check the board pinout and motor driver. The MPU-6050 uses I²C, and pin A1 controls the vibration motor driver.
4. Upload the sketch and open Serial Monitor at **9600 baud**. Look for `Connected`, then compare the `axis z` readings with the sensor upright and tilted. If both readings stay on the same side of 65, check how the sensor is mounted before changing the cutoff.

## Motor control on the Uno R3

In the sketch, `VM` refers to pin A1, so `analogWrite(VM, 300)` is equivalent to `analogWrite(A1, 300)`. A1 on the Uno R3 doesn't support PWM. Here it simply switches the motor on and off for a one-second pulse.
