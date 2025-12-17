#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
#include <DHT.h>

// Definisi untuk LED Dot Matrix
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW // Biasanya FC16 untuk modul pasaran
#define MAX_DEVICES 3  // Karena 24x8 terdiri dari 3 modul 8x8
#define CLK_PIN   13
#define DATA_PIN  11
#define CS_PIN    10

// Definisi untuk Sensor DHT
#define DHTPIN 2
#define DHTTYPE DHT11 // Ganti ke DHT22 jika menggunakan sensor DHT22
DHT dht(DHTPIN, DHTTYPE);

// Inisialisasi LED Matrix
MD_Parola P = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

char msg[20]; // Variabel penyimpan teks yang akan ditampilkan

void setup() {
  P.begin();
  P.setIntensity(2); // Atur kecerahan (0-15)
  P.displayClear();
  
  dht.begin();
}

void loop() {
  // Membaca data dari sensor
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  // Cek jika sensor gagal membaca
  if (isnan(h) || isnan(t)) {
    P.print("Error");
    return;
  }

  // Membuat format teks: "T: 25C  H: 60%"
  // dtostrf digunakan untuk mengubah float ke string
  char tempStr[6], humStr[6];
  dtostrf(t, 2, 1, tempStr);
  dtostrf(h, 2, 0, humStr);
  
  sprintf(msg, "T:%sC H:%s%%", tempStr, humStr);

  // Menampilkan teks berjalan (Scrolling)
  if (P.displayAnimate()) {
    P.displayText(msg, PA_CENTER, 100, 2000, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
    P.displayReset();
  }
}
