
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// Inisialisasi LCD (alamat I2C, jumlah kolom, jumlah baris)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Inisialisasi motor servo
Servo myservo;

// Pin Sensor Ultrasonik
const int trigPin1 = 6;  // Pin Trigger untuk Sensor 1 (Pintu Masuk)
const int echoPin1 = 7;  // Pin Echo untuk Sensor 1 (Pintu Masuk)
const int trigPin2 = 8;  // Pin Trigger untuk Sensor 2 (Pintu Keluar)
const int echoPin2 = 9;  // Pin Echo untuk Sensor 2 (Pintu Keluar)

// Variabel Slot Parkir
int Slot = 4;   // Jumlah total slot parkir
int flag1 = 0; // Penanda untuk sensor pintu masuk
int flag2 = 0; // Penanda untuk sensor pintu keluar

// Batas Jarak (dalam cm)
const int distanceThreshold = 10; // Sesuaikan nilai ini dengan kondisi pemasangan

void setup() {
  Serial.begin(9600);

  // Inisialisasi LCD
  lcd.init();
  lcd.backlight();

  // Mengatur pin sensor ultrasonik
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);

  // Menghubungkan motor servo
  myservo.attach(2); // Servo terhubung ke pin 2
  myservo.write(100); // Posisi awal (palang tertutup)

  // Menampilkan pesan sambutan
  lcd.setCursor(0, 0);
  lcd.print("    ARDUINO    ");
  lcd.setCursor(0, 1);
  lcd.print(" PARKING SYSTEM ");
  delay(2000);
  lcd.clear();
}

long getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH);
  return duration * 0.034 / 2; // Mengubah durasi menjadi jarak dalam cm
}

void smoothServoMove(int startPos, int endPos) {
  int step = (startPos < endPos) ? 1 : -1;
  for (int pos = startPos; pos != endPos; pos += step) {
    myservo.write(pos);
    delay(5); // Mengatur jeda agar pergerakan servo lebih halus
  }
  myservo.write(endPos); // Memastikan servo mencapai posisi akhir
}

void loop() {
  // Mengukur jarak dari sensor pintu masuk
  long distance1 = getDistance(trigPin1, echoPin1);
  Serial.print("Distance 1: ");
  Serial.println(distance1);

  // Mengukur jarak dari sensor pintu keluar
  long distance2 = getDistance(trigPin2, echoPin2);
  Serial.print("Distance 2: ");
  Serial.println(distance2);

  // Memeriksa apakah terdapat kendaraan yang terdeteksi pada sensor masuk
  if (distance1 < distanceThreshold && flag1 == 0) {
    Serial.println("Car detected at Entry");
    if (Slot > 0) {
      flag1 = 1;
      smoothServoMove(100, 0); // Membuka palang secara perlahan
      Slot = Slot - 1;  // Mengurangi jumlah slot parkir yang tersedia
      Serial.println("Gate opened for Entry");
    } else {
      lcd.setCursor(0, 0);
      lcd.print("    SORRY :(    ");
      lcd.setCursor(0, 1);
      lcd.print("  Parking Full  ");
      delay(3000);
      lcd.clear();
    }
  }

  // Memeriksa apakah terdapat kendaraan yang terdeteksi pada sensor keluar
  if (distance2 < distanceThreshold && flag2 == 0) {
    Serial.println("Car detected at Exit");
    flag2 = 1;
    smoothServoMove(100, 0); // Membuka palang secara perlahan
    Slot = min(Slot + 1, 4);  // Menambah slot parkir yang tersedia, maksimal 4
    Serial.println("Gate opened for Exit");
  }

  // Mengatur ulang penanda dan menutup palang setelah kendaraan melewati gerbang
  if (flag1 == 1 || flag2 == 1) {
    delay(3000); // Menunggu kendaraan melewati palang
    smoothServoMove(0, 100); // Menutup palang secara perlahan
    flag1 = 0;
    flag2 = 0;
    Serial.println("Gate closed");
  }

  // Menampilkan jumlah slot parkir yang tersedia pada LCD
  lcd.setCursor(0, 0);
  lcd.print("    WELCOME!    ");
  lcd.setCursor(0, 1);
  lcd.print("Slot Left: ");
  lcd.print(Slot);

  delay(1000); // Memberikan jeda singkat agar perulangan tidak berjalan terlalu cepat
}
