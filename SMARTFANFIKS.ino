// Definisi untuk Blynk dan sensor DHT
#define BLYNK_TEMPLATE_ID "TMPL65-4V8uec"
#define BLYNK_TEMPLATE_NAME "Controler"
#define BLYNK_AUTH_TOKEN "cvwXrd4w1X4RBE30YyOeMFC8JWsbHu5B"
#define DHTPIN  12
#define DHTTYPE DHT11 // Mengubah tipe sensor menjadi DHT11

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Inisialisasi sensor DHT
DHT dht(DHTPIN, DHTTYPE);

// Inisialisasi LCD I2C
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Kredensial WiFi
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "y"; // Ganti dengan SSID WiFi Anda
char pass[] = "20202020"; // Ganti dengan password WiFi Anda

// Variabel untuk mode manual dan status lampu
bool manualMode = false;
bool lampState = false;

// Handler untuk Blynk untuk menangani perubahan status dari aplikasi
BLYNK_WRITE(V0)
{
  manualMode = param.asInt(); // Menyalakan atau mematikan mode manual
  lampState = param.asInt();  // Menyalakan atau mematikan lampu
}

void setup(){
  Serial.begin(9600);
  Serial.println("Kontrol Lampu Otomatis");

  // Inisialisasi LCD
  lcd.init();
  lcd.backlight();

  // Inisialisasi sensor DHT
  dht.begin();

  // Set pin lampu sebagai output
  pinMode(18, OUTPUT);

  // Koneksi ke WiFi
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

  // Koneksi ke Blynk
  Blynk.begin(auth, ssid, pass);
  while (!Blynk.connect()) {
    // Tunggu sampai terkoneksi
  }
}

void loop(){
  Blynk.run();

  // Baca data suhu dan kelembapan
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  // Kontrol lampu berdasarkan mode manual atau otomatis
  if (manualMode) {
    digitalWrite(18, lampState ? HIGH : LOW);
  } else {
    if (t >= 33){
      digitalWrite(18, HIGH);
    } else {
      digitalWrite(18, LOW);
    }
  }

  // Tampilkan data suhu dan kelembapan pada LCD
  lcd.setCursor(0,0);
  lcd.print("Suhu: ");
  lcd.print(t, 1); // Tampilkan dengan 1 angka desimal
  lcd.print(" C");

  lcd.setCursor(0,1);
  lcd.print("Lembab: ");
  lcd.print(h, 1); // Tampilkan dengan 1 angka desimal
  lcd.print(" %");

  // Kirim data suhu dan kelembapan ke Blynk
  Blynk.virtualWrite(V1, t);
  Blynk.virtualWrite(V2, h);

  // Tampilkan data pada Serial Monitor untuk debugging
  Serial.print("Suhu = ");
  Serial.print(t);
  Serial.println(" C");
  Serial.print("Kelembaban = ");
  Serial.print(h);
  Serial.println(" %");

  // Tunda sejenak sebelum membaca data berikutnya
  delay(2000);
}
