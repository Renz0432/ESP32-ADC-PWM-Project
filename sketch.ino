// Group 6
// Members:
// Arpon, Jane Valerie P.
// Castillo, Renz Mickel F.
// Lantajo, Jenny C.
// Melo, Marielle
// Sotalbo, Leyden Joy

// Assigning Components
#define LED_PIN 5
#define LDR_PIN 35
#define POT_PIN 34
#define NTC_PIN 32

int ldrValue = 0;
int potValue = 0;
int brightness = 0;

#define PWM_Channel 0 // This defines what PWM channel the ESP32 should use.
#define PWM_Resolution 8 // The resolution of the PWM or the steps for each cycle of the ESP32 (4-bit = 15 steps, 8-bit = 255 steps).
#define PWM_Frequency 1000 // The frequency of the PWM, how frequent should the PWM go high.

float brightness_percentage = 0;
float lux = 0;
float temperature = 0;

float ntcBetaCoefficient = 3950;
const float GAMMA = 0.7;
const float RL10 = 50;


void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  ledcAttachChannel(LED_PIN, PWM_Frequency, PWM_Resolution, PWM_Channel);
}

void loop() {

  // LDR Convert to Lux
  ldrValue = analogRead(LDR_PIN);

  float voltage = ldrValue / 4095.0 * 5.0;
  float resistance = 2000 * voltage / (1 - voltage / 5.0);
  lux = pow(RL10 * 1000 * pow(10, GAMMA) / resistance, (1 / GAMMA));

  // LED Control using Lux
  if (lux < 500) 
  {
    potValue = analogRead(POT_PIN);

    brightness = map(potValue, 0, 4095, 0, 255);
    brightness_percentage = (potValue / 4095.0) * 100.0;

    analogWrite(LED_PIN, brightness);
  }
  
  else 
  {
    potValue = 0;
    brightness_percentage = 0;

    analogWrite(LED_PIN, 0);
  }

  // NTC Temperature Sensor
  int ntcValue = analogRead(NTC_PIN);

  float celsius = 1 / (log(1 / (4095. / ntcValue - 1)) / ntcBetaCoefficient + 1.0 / 298.15) - 273.15;

  // Round to nearest 0.1

  // Serial Monitor Output
  Serial.print("Potentiometer: ");
  Serial.print(brightness_percentage, 1);
  Serial.print("%");

  Serial.print(" | LDR: ");
  Serial.print(ldrValue);

  Serial.print(" | Lux: ");
  Serial.print(lux);

  Serial.print(" | NTC Temp: ");
  Serial.print(celsius);
  Serial.print(" C");

  Serial.print(" | Status: ");
  Serial.println(lux < 500 ? " Night" : " Day");
  delay(100);
}