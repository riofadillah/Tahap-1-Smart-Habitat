#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT22
#define SOIL_PIN A0

const int BATAS_KERING = 460;  // Sebelumnya 600
const int BATAS_BASAH  = 350;  // Sebelumnya 400

DHT dht(DHTPIN, DHTTYPE);

String sessionId = "S1";
bool isRecording = false;
unsigned long lastMillis = 0;
const unsigned long INTERVAL = 15000; // Rekam tiap 15 detik

void setup() {
  Serial.begin(115200);
  dht.begin();
  delay(1000);
  Serial.println("# Akuisisi siap - Kandang Blue-Tongue Skink (Auto-Label: Kering / Ideal / Basah)");
  Serial.println("# Perintah: S <id> (set sesi), R (rekam), P (jeda), C (cek)");
}

void loop() {

  if (Serial.available() > 0) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd.startsWith("S ") || cmd.startsWith("s ")) {
      sessionId = cmd.substring(2);
      sessionId.trim();
      Serial.println("# session_id = " + sessionId);
    } 
    else if (cmd.equalsIgnoreCase("R")) {
      isRecording = true;
      lastMillis = millis() - INTERVAL; // Langsung baca saat R ditekan
      Serial.println("# rekaman dimulai");
    } 
    else if (cmd.equalsIgnoreCase("P")) {
      isRecording = false;
      Serial.println("# rekaman dijeda");
    } 
    else if (cmd.equalsIgnoreCase("C")) {
      readAndPrint();
    }
  }

  if (isRecording && (millis() - lastMillis >= INTERVAL)) {
    lastMillis = millis();
    readAndPrint();
  }
}

void readAndPrint() {
  float suhu = dht.readTemperature();
  float rh = dht.readHumidity();
  int soilRaw = analogRead(SOIL_PIN);

  String autoLabel;
  if (soilRaw > BATAS_KERING) {
    autoLabel = "Kering";
  } else if (soilRaw >= BATAS_BASAH) {
    autoLabel = "Ideal";
  } else {
    autoLabel = "Basah";
  }

  String status = "OK";
  String suhuStr = String(suhu, 1);
  String rhStr = String(rh, 1);

  if (isnan(suhu) || isnan(rh)) {
    status = "DHT_ERR";
    suhuStr = "NAN";
    rhStr = "NAN";
  }

  String line = "DATA," + sessionId + "," + suhuStr + "," + rhStr + ","
                + String(soilRaw) + "," + autoLabel + "," + status;
  Serial.println(line);
}