#include <Arduino.h>
#include <WiFi.h>
#include <Adafruit_NeoPixel.h>    //library built in rgb

#define LED_PIN 48
#define NUM_LEDS 1
Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

//ini kenapa pakai pointer, krn SSID mengambil alamat DMJ01_5G jadinya nanti ketika
//SSID dipanggil, dia ga cuma nimpa/ganti teks tapi juga masukin alamat dan subtitusi (beda sm define)
//yang password juga sama
const char* SSID = "farahhh"; 
const char* Password = "1grape23";

//melakukan cetak ssid dan password 
//fungsi 1, dengan parameter dan tanpa menggunakan return 
  void printWifi (String ssid, String katasandi) {
    Serial.print ("Nama WiFi    : ");
    Serial.println (ssid);
    Serial.print ("Kata Sandi   : ");
    Serial.println (katasandi);
  }

//mencetak ip address yang didapet dari wifi
//fungsi 2, dengan parameter dan menggunakan return
  String printIP (String IPadress) {
    return "IP Address Wi-Fi      :" + IPadress;
  }

//proses menghubungkan esp32-s3 ke wi-fi
//fungsi 3, tanpa parameter dan tanpa return
  void ConnectToWifi(){
    WiFi.begin(SSID, Password);
    Serial.print("Connecting Device to Wi-Fi");
    while (WiFi.status() != WL_CONNECTED){
      delay(500);
      Serial.println(".");
    } 
    Serial.println("Terhubung Ke Wi-Fi");
    Serial.println("siap digunakan");
  }

//memeriksa koneksi wi-fi dengan if else memanfaatkan builtin rgb
//fungsi 4, tanpa parameter dan dnegan return
  uint32_t cekKoneksi(){
    int status_koneksi = WiFi.RSSI();

    //dalam satuan dbm (decibel miliwatt, 
    //makin tinggi angkanya makin bagus/deket sm router)
    if (status_koneksi >= -50){
      Serial.println("Koneksi Bagus");
      return strip.Color(0, 255, 0);
  } else if (status_koneksi >= - 70){
      Serial.println("Koneksi Lumayan");
      return strip.Color(255, 255, 0);
  } else {
      Serial.println("Koneksi Buruk");
      return strip.Color(255, 0, 0);
  }
}

void setup() {
  Serial.begin(115200);
  strip.begin();
  strip.show();

  printWifi(SSID, Password);
  Serial.println(" ");
  ConnectToWifi();
  Serial.println(" ");

  Serial.println (printIP(WiFi.localIP().toString()));
  Serial.println (" ");
  //krn mau ngeprint ip, fungsinya dipanngil trus ambil sintaks yg ngambil ip dan ngeprint ip
  //krn di funsgi atas blum ada yg gunain buat ngambil ip nya

  //sintaks buuat nampilin warna itu (index/jumlah lampu, warna yang mau dikeluarin)
  //tapi karena set warna dah dideclare difungsi, tinggal panggil aja
  strip.setPixelColor(0, cekKoneksi());
  strip.show();
}

void loop() {
  
}


