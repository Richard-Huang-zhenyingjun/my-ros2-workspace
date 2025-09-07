# Create Arduino directory in your workspace
mkdir -p ~/ros2_ws/arduino_code
cd ~/ros2_ws/arduino_code

# Create a serial communication example that could work with ROS2
cat > ros_arduino_bridge.ino << 'EOF'
// Arduino code that can communicate with ROS2 via serial
#define LED_PIN LED_BUILTIN
#define PUBLISH_RATE 1000  // milliseconds

unsigned long lastPublishTime = 0;
int counter = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  while (!Serial) {
    ; // Wait for serial port to connect
  }
  Serial.println("Arduino ROS2 Bridge Ready!");
}

void loop() {
  // Check for incoming commands from ROS2
  if (Serial.available() > 0) {
    char command = Serial.read();
    processCommand(command);
  }

  // Publish sensor data at regular intervals
  unsigned long currentTime = millis();
  if (currentTime - lastPublishTime >= PUBLISH_RATE) {
    publishSensorData();
    lastPublishTime = currentTime;
  }
}

void processCommand(char cmd) {
  switch(cmd) {
    case '1':
      digitalWrite(LED_PIN, HIGH);
      Serial.println("LED:ON");
      break;
    case '0':
      digitalWrite(LED_PIN, LOW);
      Serial.println("LED:OFF");
      break;
    case 's':
      // Send status
      Serial.print("STATUS:");
      Serial.println(digitalRead(LED_PIN) ? "LED_ON" : "LED_OFF");
      break;
    default:
      Serial.print("Unknown command: ");
      Serial.println(cmd);
  }
}

void publishSensorData() {
  // Simulate sensor data
  int sensorValue = analogRead(A0);
  
  // Format: JSON-like string that ROS2 can parse
  Serial.print("{\"counter\":");
  Serial.print(counter++);
  Serial.print(",\"sensor\":");
  Serial.print(sensorValue);
  Serial.print(",\"timestamp\":");
  Serial.print(millis());
  Serial.println("}");
}
