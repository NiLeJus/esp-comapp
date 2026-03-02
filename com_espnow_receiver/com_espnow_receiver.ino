#include <esp_now.h>
#include <WiFi.h>

typedef struct __attribute__((packed)) {
  int counter;
  char msg[32];
} payload_t;

payload_t incoming;

void onReceive(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  // MAC de l'émetteur (source)
  const uint8_t *mac = info->src_addr;

  Serial.print("De MAC: ");
  for (int i = 0; i < 6; i++) {
    Serial.printf("%02X", mac[i]);
    if (i < 5) Serial.print(":");
  }
  Serial.println();

  if (len == sizeof(payload_t)) {
    memcpy(&incoming, data, sizeof(incoming));
    Serial.print("Reçu counter=");
    Serial.print(incoming.counter);
    Serial.print(" msg=");
    Serial.println(incoming.msg);
  } else {
    Serial.print("Taille inattendue: ");
    Serial.println(len);
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Erreur init ESP-NOW");
    return;
  }

  esp_now_register_recv_cb(onReceive);

  Serial.println("Récepteur prêt (ESP-NOW).");
}

void loop() {}