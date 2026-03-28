#include <HID-Project.h>

#define TRIGGER_PIN 7
#define ECHO_PIN 6
#define MAX_DISTANCE 40
#define VOLUME_STEP 5

NewPing sonar(TRIGGER_PIN, ECHO_PIN);
int lastDistance = 0;

void setup() {
  Serial.begin(9600);
  BootKeyboard.begin();
  delay(5000); // Delay to allow time for the computer to detect the Arduino board.
}

void loop() {
  delay(1000); // Delay between measurements (adjust as needed)

  unsigned int distance = sonar.ping_cm();

  if (distance == 0 || distance > MAX_DISTANCE) {
    // No object detected or out of range
    return;
  } else if (distance >= 0 && distance <= 15) {
    for (int i = 0; i < VOLUME_STEP; i++) {
      BootKeyboard.write(KEY_MEDIA_VOLUME_INC);
      delay(50);
    }
    Serial.println("right");
  } else if (distance > 15) {
    for (int i = 0; i < VOLUME_STEP; i++) {
      BootKeyboard.write(KEY_MEDIA_VOLUME_DEC);
      delay(50);
    }
    Serial.print("Left ");
    Serial.print(distance);
    Serial.println(" cm");
  }
}