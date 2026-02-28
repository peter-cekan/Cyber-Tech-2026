#include <WiFi.h>
#include <esp_now.h>

#define JOY_X 34
#define JOY_Y 35

#define CENTER 2048
#define DEADZONE 400   // zone neutre

// MAC du récepteur
uint8_t receiverMac[] = {0x14,0x33,0x5C,0x0B,0x52,0x88};

void setup() {
  WiFi.mode(WIFI_STA);
  esp_now_init();

  esp_now_peer_info_t peer{};
  memcpy(peer.peer_addr, receiverMac, 6);
  esp_now_add_peer(&peer);
}

void loop() {
  char msg[8];

  int x = analogRead(JOY_X);
  int y = analogRead(JOY_Y);

  int dx = x - CENTER;
  int dy = y - CENTER;

  // zone neutre
  if (abs(dx) < DEADZONE && abs(dy) < DEADZONE) {
    strcpy(msg, "stop");
  }
  else {
    // on prend l’axe le plus fort
    if (abs(dx) > abs(dy)) {
      if (dx > 0) strcpy(msg, "haut");
      else        strcpy(msg, "bas");
    } else {
      if (dy > 0) strcpy(msg, "droite");
      else        strcpy(msg, "gauche");
    }
  }

  esp_now_send(receiverMac, (uint8_t*)msg, sizeof(msg));
  delay(40);
}
²