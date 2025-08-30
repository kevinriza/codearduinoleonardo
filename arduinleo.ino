#include <Keyboard.h>
void setup() {
  Serial.begin(9600);
  Keyboard.begin();
}
void loop() {
  static bool sent = false;  // Flag untuk menandai sudah kirim atau belum
  if (Serial.available() > 0) {
    String inputString = Serial.readStringUntil('\n');
    inputString.trim();
    if (inputString.length() > 0) {
      Keyboard.print(inputString);
      Keyboard.write(KEY_RETURN);
      Serial.print("Dikirim ke keyboard: ");
      Serial.println(inputString);
      sent = true;  // Tandai sudah kirim
    }
  }
  // Tunggu sampai serial kosong dan reset flag agar bisa kirim input baru
  if (Serial.available() == 0 && sent) {
    sent = false;
  }
}