#include <esp_now.h>
#include <WiFi.h>

typedef struct __attribute__((packed)) {
  int counter;
  char msg[32];
} payload_t;

payload_t outgoing;

uint8_t peerAddress[] = {0xEC, 0x64, 0xC9, 0xA4, 0xD1, 0xFC};

void onSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  Serial.print("Envoi -> ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "OK" : "FAIL");

  if (info) {
    Serial.print("MAC dest: ");
    for (int i = 0; i < 6; i++) {
      Serial.printf("%02X", info->des_addr[i]);
      if (i < 5) Serial.print(":");
    }
    Serial.println();
  }
}

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  Serial.print("MAC émetteur: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("Erreur: esp_now_init()");
    return;
  }

  esp_now_register_send_cb(onSent);

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, peerAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Erreur: esp_now_add_peer()");
    return;
  }

  Serial.println("Émetteur prêt (ESP-NOW).");
}

void loop() {
  static int c = 0;

  outgoing.counter = c++;
  snprintf(outgoing.msg, sizeof(outgoing.msg), "https://openelab.io/fr/blogs/learn/esp-now-eight-points-you-must-know %d", outgoing.counter);

  esp_err_t result = esp_now_send(peerAddress, (uint8_t *)&outgoing, sizeof(outgoing));

  Serial.print("esp_now_send() -> ");
  Serial.println(result == ESP_OK ? "ESP_OK" : "ERR");

  delay(500);
}
