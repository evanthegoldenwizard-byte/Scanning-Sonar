# Scanning Sonar

An ESP32-based scanning sonar that measures distance across a 180° field of view and renders the results as a radar-style display on a color LCD.

## Demonstration

[![Scanning Sonar demonstration](https://img.youtube.com/vi/yrXSZXImaVU/maxresdefault.jpg)](https://youtu.be/yrXSZXImaVU)

▶️ [Watch the demonstration on YouTube](https://youtu.be/yrXSZXImaVU)

## Features

- Scans a 180° field of view using a servo-mounted ultrasonic sensor
- Displays detected objects as points on a semicircular radar interface
- Provides a live sweep line showing the sensor's current direction
- Includes a manual distance-measurement mode
- Reports when an object is outside the configured measurement range
- Uses trigonometry to convert angle and distance measurements into screen coordinates

## Operating Modes

### Scan Mode

When powered on, the project starts in Scan Mode. The servo automatically sweeps from 0° to 180° and back again, recording one distance measurement every 3°. The LCD displays the measurements as red points within the scanning arc.

Press **A** to return to Scan Mode. The servo resets to 0° before scanning begins.

### Distance Mode

Press **B** to enter Distance Mode. The servo stops sweeping and can be aimed manually:

- Hold **Left** to rotate the sensor left
- Hold **Right** to rotate the sensor right
- The measured distance is shown at the bottom of the display
- If no object is detected within range, the display reports that the measurement is out of range

## Hardware

- ESP32-based development board
- Ultrasonic sonar sensor
- Servo motor
- Color LCD/TFT display
- Four push buttons: A, B, Left, and Right
- Jumper wires and a battery/power source

## Wiring

| Component | Connection |
|---|---|
| Servo signal | ESP32 GPIO 13 |
| Servo power | 5 V |
| Servo ground | Ground |
| Sonar trigger | ESP32 GPIO 14 |
| Sonar echo | ESP32 GPIO 15 |
| Sonar power | 3.3 V |
| Sonar ground | Ground |

The LCD is connected to the ESP32 through its display interface, including chip select, data/command, reset, SPI clock, SPI MOSI, power, and ground connections.

## How It Works

The ultrasonic sensor emits a pulse and measures the time required for the echo to return. That time is converted into a distance in centimeters. Each distance is stored according to the servo's current angle.

The project stores 61 measurements, corresponding to one measurement every 3° across the 180° scan. During display updates, each angle-distance pair is converted from polar coordinates into an LCD pixel location:

```cpp
pingX = 159 - (cos((angle * 3) * (M_PI / 180)) * (distance * rate));
pingY = 60 + (sin((angle * 3) * (M_PI / 180)) * (distance * rate));
```

The resulting point is drawn inside the semicircular radar display. The sweep line is erased and redrawn as the servo moves.

## Important Code

### Controlling the sweep and sweep line

```cpp
myServo.write(position);

int x = cos(position * (M_PI / 180)) * 135;
int y = sin(position * (M_PI / 180)) * 135;

drawLines(x, y, oldX, oldY);

oldX = 159 - x;
oldY = 60 + y;
```

The servo position is converted into an endpoint on the radar display using sine and cosine. The previous endpoint is saved so that the old sweep line can be cleared before the new one is drawn.

### Plotting measurements

```cpp
for (int dex = 0; dex <= 60; dex++) {
    if (numbers[dex] <= range) {
        pingX = 159 - (cos((dex * 3) * (M_PI / 180)) *
                       (numbers[dex] * rate));

        pingY = 60 + (sin((dex * 3) * (M_PI / 180)) *
                      (numbers[dex] * rate));

        tft.fillCircle(pingX, pingY, 1, ST77XX_RED);
    }
}
```

Each stored measurement is plotted only if it falls within the configured display range. The `rate` value scales centimeters into pixels so the maximum measured range fits within the radar arc.

## Challenges and Lessons Learned

- Resolved a library compatibility issue between the servo and display libraries by changing to an earlier library version.
- Fixed inaccurate radar scaling caused by integer division. The scale factor needed to be stored as a `float` rather than an `int`.
- Learned how to control a color LCD, draw smooth motion, place text, and build a graphical interface from basic shapes and pixels.

## Future Improvements

- Stream the display to a phone or computer over Wi-Fi
- Add an alarm or buzzer when an object enters a configurable safety zone
- Add remote control for Distance Mode
- Improve the enclosure and mechanical mounting for the sensor

## Author

**Evan Miller**

This project was developed as a final project for ECEN 100: Introduction to Electrical and Computer Engineering.
