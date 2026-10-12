const int pins[2] = {A0, A1};
const char* names[2] = {"low_Pa", "high_Pa"};
const float cal[2] = {1.0, 1.0};
const float Air_Density = 1.2;
const float Pa_Per_Count = 3300.0 / 4095.0 * 2.0;

float zero_counts[2] = {0, 0};
float peak_pa = 0;

float read_counts(int pin) {
  long total = 0;
  for (int i = 0; i < 32; i++) total += analogRead(pin);
  return total / 32.0;
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  delay(500);
  for (int s = 0; s < 2; s++) {
    for (int i = 0; i < 50; i++) {
      zero_counts[s] += read_counts(pins[s]) / 50;
      delay(5);
    }
  }
}

void loop() {
  static unsigned long next_ms = 0;
  if (millis() < next_ms) return;
  next_ms = millis() + 20;

  float highest = 0;
  for (int s = 0; s < 2; s++) {
    float pa = (read_counts(pins[s]) - zero_counts[s]) * Pa_Per_Count * cal[s];
    highest = max(highest, pa);
    Serial.print(names[s]);
    Serial.print(":");
    Serial.print(pa, 1);
    Serial.print(" ");
  }
  peak_pa = max(peak_pa, highest);
  Serial.print("peak_Pa:");
  Serial.print(peak_pa, 1);
  Serial.print(" speed_ms:");
  Serial.println(sqrt(2 * highest / Air_Density), 1);
}
