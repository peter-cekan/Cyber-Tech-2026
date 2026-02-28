#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

#define IN1 4     // broche 1
#define IN2 19    // broche 2
#define IN3 21    // broche 3
#define IN4 22    // broche 4
#define BUZZER 18

bool bipFait = false;

void bipConnexion() {
  tone(BUZZER, 523); delay(120); noTone(BUZZER); delay(80);
  tone(BUZZER, 659); delay(120); noTone(BUZZER); delay(80);
  tone(BUZZER, 784); delay(120); noTone(BUZZER);
}

void stopAll() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void setPins(bool p1, bool p2, bool p3, bool p4) {
  digitalWrite(IN1, p1 ? HIGH : LOW);
  digitalWrite(IN2, p2 ? HIGH : LOW);
  digitalWrite(IN3, p3 ? HIGH : LOW);
  digitalWrite(IN4, p4 ? HIGH : LOW);
}

void onRecv(const esp_now_recv_info_t*, const uint8_t* data, int len) {
  char msg[8];
  memcpy(msg, data, sizeof(msg));

  if (!bipFait) {
    bipConnexion();
    bipFait = true;
  }

  stopAll();

  // --- Mapping corrigé ---
  if      (strcmp(msg, "haut") == 0)   setPins(false, true,  true,  false);  // 2 + 3
  else if (strcmp(msg, "bas") == 0)    setPins(true,  false, false, true);   // 1 + 4
  else if (strcmp(msg, "gauche") == 0) setPins(false, true,  false, true);   // 2 + 4
  else if (strcmp(msg, "droite") == 0) setPins(true,  false, true,  false);  // 1 + 3
  else                                  stopAll();  // stop
}

void setup() {
  Serial.begin(115200);
  delay(300);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  stopAll();

  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true, true);
  WiFi.setAutoReconnect(false);

  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW INIT FAIL");
    while (1) delay(100);
  }

  esp_now_register_recv_cb(onRecv);

  Serial.println("RECEPTEUR PRET");
}

void loop() {
  // rien
}