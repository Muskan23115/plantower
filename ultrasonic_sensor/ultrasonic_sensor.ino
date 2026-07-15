const int TRIG_PIN = 6; 
const int ECHO_PIN = 7; 
const int Buzzer_PIN = 11; 
const int DISTANCE_THRESHOLD = 18; 

float duration_us, distance_cm; 

void setup() { 
  // Initialize serial communication and pin modes
  Serial.begin(9600);      
  pinMode(TRIG_PIN, OUTPUT); 
  pinMode(ECHO_PIN, INPUT);  
  pinMode(Buzzer_PIN, OUTPUT); 
} 

void loop() { 
  // Generate a 10-microsecond pulse to trigger the sensor
  digitalWrite(TRIG_PIN, HIGH); 
  delayMicroseconds(10); 
  digitalWrite(TRIG_PIN, LOW); 
  
  // Measure the duration of the echo pulse
  duration_us = pulseIn(ECHO_PIN, HIGH); 
  
  // Calculate the distance (speed of sound is ~0.034 cm/us)
  distance_cm = 0.017 * duration_us; 
  
  // Check if an object is closer than the threshold
  if(distance_cm < DISTANCE_THRESHOLD) {
    digitalWrite(Buzzer_PIN, HIGH); // Turn buzzer ON
  } else {
    digitalWrite(Buzzer_PIN, LOW);  // Turn buzzer OFF
  }
  
  // Print the distance to the Serial Monitor
  Serial.print("distance: "); 
  Serial.print(distance_cm); 
  Serial.println(" cm"); 
  
  // Wait half a second before taking the next reading
  delay(500); 
}