#define PH_PIN A0
#define ADC_RES 1023.0
#define V_REF 5.0

float teganganFiltered = 0.0;
float alpha = 0.1;

//(rata-rata tegangan pH4 ≈ 4.585 V) dan data pH 6.86 sebelumnya (tegangan ≈ 4.280 V)
//m = (6.86 − 4.00) / (4.280 − 4.585) = −9.3698
//c = 4.00 − (m × 4.585235) = 46.9628
// Kalibrasi baru (berdasarkan data terakhir)
const float m = -9.3698207747;
const float c = 46.9628329158;

void setup() {
  Serial.begin(9600);
  delay(1000);
  Serial.println("Sensor pH (Kalibrasi baru)");
  Serial.print("m = "); Serial.println(m, 6);
  Serial.print("c = "); Serial.println(c, 6);
}

void loop() {
  int adcValue = analogRead(PH_PIN);
  float teganganBaru = adcValue * (V_REF / ADC_RES);

  // Filter low-pass
  teganganFiltered = (alpha * teganganBaru) + ((1 - alpha) * teganganFiltered);

  float ph = m * teganganFiltered + c;

  Serial.print("ADC: "); Serial.print(adcValue);
  Serial.print(" | Tegangan: "); Serial.print(teganganFiltered, 3); Serial.print(" V");
  Serial.print(" | pH: "); Serial.println(ph, 2);

  delay(1000);
}