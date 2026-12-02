# ECE-362-Final-Project

Sound-tracking phone stand firmware for the Purdue Proton (RP2350) using the
Pico SDK and PlatformIO.

## Tracking behavior

- The stereo I2S microphones on GPIO 6 (BCLK), GPIO 7 (WS), and GPIO 8 (DATA)
  are 7 inches apart and estimate sound direction with interpolated
  cross-correlation for smoother angles between sample delays. A lower amplitude
  gate picks up quieter sounds, while the correlation-confidence check continues
  to reject noise.
- The ultrasonic sensor uses GPIO 10 (TRIG) and GPIO 11 (ECHO). With the sensor
  fixed straight ahead, a range between 20 and 150 cm plots an echo on the
  centerline. The echo marker turns green when the audio bearing is within
  8 degrees of center. An echo can come from any reflector in the sensor beam.
- The ILI9341 240x320 SPI display uses SPI1: DC GPIO 12, CS GPIO 13, SCK GPIO 14,
  MOSI GPIO 15, and RESET GPIO 16. SDO can stay disconnected. Boot flashes red,
  green, and blue before showing the signed audio bearing and radar.
- The servo signal is on GPIO 18. The microphone pair is fixed, so its detected
  bearing is used as an absolute direction: the servo targets its center plus
  the negated sound angle. A centered bearing returns the servo to center.
  Microphone estimates are ignored for 250 ms after servo movement to avoid
  mistaking actuator noise for a centered sound. The display keeps the last
  detected bearing through silence. Every accepted audio estimate updates the
  servo target; without a valid estimate the servo holds its last position.
  Weak audio correlation is rejected; accepted angles use a rolling median,
  exponential smoothing, and a stable-direction lock. Candidate estimates can
  be up to 300 ms apart. Servo movement is limited to 30 degrees per update
  between accepted detections.
- Raw direction is relative to the microphone pair. If servo motion goes the
  wrong way for your mechanical setup, reverse the angle mapping in `src/main.c`.

## Wiring notes

- Connect all grounds together. Power the servo from a suitable external supply
  rather than the Proton board, and connect the supply ground to board ground.
- HC-SR04-style sensors commonly drive ECHO at 5 V. Use a level shifter or
  resistor divider to bring ECHO down to a safe 3.3 V before connecting GPIO 11.
- Verify the microphone channel order and the servo's safe pulse-width range
  before mounting the phone.
