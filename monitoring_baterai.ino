// --- 1. KONFIGURASI BLYNK ---
#define BLYNK_TEMPLATE_ID "TMPL6dBXbJ48a"
#define BLYNK_TEMPLATE_NAME "pemantauan baterai PLTS"
#define BLYNK_AUTH_TOKEN "ury5Wo0POk1Iu9qHYQ8_lYsXdE6yUat0"

#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Wire.h>
#include <Adafruit_INA219.h>

// --- 2. KONFIGURASI WIFI & PIN ---
char ssid[] = "OPPO A52";
char pass[] = "87654321";

const int buzzerPin = D5; // Pin D5 (GPIO 14) untuk Buzzer

Adafruit_INA219 ina219;
BlynkTimer timer;

// --- 3. KALIBRASI BATAS TEGANGAN BATERAI (PLTS 24V) ---
float minVolt = 24.0; // Kapasitas 0%
float maxVolt = 27.2; // Kapasitas 100%

float batasDeepDischarge = 24.4; // Batas bawah (pengosongan berlebih)
float batasOvercharge    = 29.2; // Batas atas (pengisian berlebih)

void bunyiOvercharge() {
  // Bunyi cepat 3x tanda pengisian berlebih
  for (int i = 0; i < 3; i++) {
    digitalWrite(buzzerPin, HIGH);
    delay(120);
    digitalWrite(buzzerPin, LOW);
    delay(100);
  }
}

void bunyiDeepDischarge() {
  // Bunyi panjang 1x tanda baterai hampir habis total
  digitalWrite(buzzerPin, HIGH);
  delay(700);
  digitalWrite(buzzerPin, LOW);
}

void kirimDataSensor() {
  float shuntVoltage = ina219.getShuntVoltage_mV();
  float busVoltage   = ina219.getBusVoltage_V();
  float current_mA   = ina219.getCurrent_mA();
  float power_mW     = ina219.getPower_mW();

  float tegangan = busVoltage + (shuntVoltage / 1000.0);
  float arus_A   = current_mA / 1000.0;
  float daya_W   = power_mW / 1000.0;

  if (abs(arus_A) < 0.01) {
    arus_A = 0.0;
    daya_W = 0.0;
  }

  float soc = ((tegangan - minVolt) / (maxVolt - minVolt)) * 100.0;
  soc = constrain(soc, 0.0, 100.0);

  // --- CEK KONDISI BATERAI (STATUS BAHASA INDONESIA) ---
  String statusBaterai = "KONDISI NORMAL";

  if (tegangan <= 1.5) {
    statusBaterai = "BATERAI TIDAK TERDETEKSI";
    tegangan = 0.0;
    soc = 0.0;
    digitalWrite(buzzerPin, LOW);
  }
  else if (tegangan >= batasOvercharge) {
    statusBaterai = "BAHAYA: PENGISIAN BERLEBIH";
    bunyiOvercharge();
  } 
  else if (tegangan <= batasDeepDischarge) {
    statusBaterai = "BAHAYA: BATERAI KOSONG";
    bunyiDeepDischarge();
  } 
  else {
    digitalWrite(buzzerPin, LOW);
  }

  // Tampilkan di Serial Monitor
  Serial.println("-----------------------------");
  Serial.printf("Tegangan : %.2f V\n", tegangan);
  Serial.printf("Arus     : %.2f A\n", arus_A);
  Serial.printf("Daya     : %.2f W\n", daya_W);
  Serial.printf("Kapasitas: %.0f %%\n", soc);
  Serial.println("Status   : " + statusBaterai);

  // Kirim data ke Virtual Pin Blynk
  Blynk.virtualWrite(V0, tegangan);
  Blynk.virtualWrite(V1, arus_A);
  Blynk.virtualWrite(V2, daya_W);
  Blynk.virtualWrite(V4, soc);           // Sesuai Battery Level (V4) di Blynk lu
  Blynk.virtualWrite(V5, statusBaterai); // Sesuaikan pin ini dengan widget Label Status lu
}

void setup() {
  Serial.begin(115200);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  Wire.begin(); // SDA = D2, SCL = D1

  if (!ina219.begin()) {
    Serial.println("Gagal nemu INA219! Cek kabel D1/D2 atau solderannya.");
    while (1) { delay(10); }
  }

  Serial.println("INA219 Aman! Menghubungkan ke Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Bunyi pendek 1x tanda alat siap
  digitalWrite(buzzerPin, HIGH);
  delay(150);
  digitalWrite(buzzerPin, LOW);

  timer.setInterval(2000L, kirimDataSensor);
}

void loop() {
  Blynk.run();
  timer.run();
}