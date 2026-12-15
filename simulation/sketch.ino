#include <Arduino.h>

uint16_t msgCounter = 100;
unsigned long lastSend = 0;

// Stores recently seen "nodeId:src:msgId" keys so each node ignores duplicate packets
String seenCache[18];
int seenIndex = 0;

bool isDuplicate(String key) {
  for (int i = 0; i < 18; i++) {
    if (seenCache[i] == key) return true;
  }
  seenCache[seenIndex] = key;
  seenIndex = (seenIndex + 1) % 18;
  return false;
}

void setup() {
  Serial.begin(115200);
  pinMode(2, OUTPUT); // Cyan LED: Node 1 (Sender)
  pinMode(4, OUTPUT); // Yellow LED: Node 2 (Relay)
  pinMode(5, OUTPUT); // Green LED: Node 3 (Destination)

  // Serial2 (RX=D21, TX=D22) handles Node 1 TX and Node 1/Node 3 RX
  Serial2.begin(9600, SERIAL_8N1, 21, 22);
  // Serial1 (RX=D18, TX=D19) handles Node 2 Relay RX and TX
  Serial1.begin(9600, SERIAL_8N1, 18, 19);

  Serial.println("[BOOT] Single-ESP32 3-Node Loopback Mesh online.");
}

void processNodePacket(uint8_t nodeId, String raw) {
  raw.trim();
  if (!raw.startsWith("PKT,")) return;

  // Format: PKT,SRC,DST,MSG_ID,TTL,TEXT
  int p1 = raw.indexOf(',');
  int p2 = raw.indexOf(',', p1 + 1);
  int p3 = raw.indexOf(',', p2 + 1);
  int p4 = raw.indexOf(',', p3 + 1);
  int p5 = raw.indexOf(',', p4 + 1);

  int src = raw.substring(p1 + 1, p2).toInt();
  int dst = raw.substring(p2 + 1, p3).toInt();
  int id  = raw.substring(p3 + 1, p4).toInt();
  int ttl = raw.substring(p4 + 1, p5).toInt();
  String text = raw.substring(p5 + 1);

  String key = String(nodeId) + ":" + String(src) + ":" + String(id);
  if (isDuplicate(key)) {
    Serial.printf("[Node %d] Ignored duplicate echo %d:%d\n", nodeId, src, id);
    return;
  }

  if (dst == nodeId) {
    Serial.printf("[Node %d] DELIVERED from Node %d: \"%s\" (TTL left: %d)\n",
                  nodeId, src, text.c_str(), ttl);
    digitalWrite(5, HIGH);
    delay(400);
    digitalWrite(5, LOW);
  } else if (ttl > 1) {
    ttl--;
    String fwd = "PKT," + String(src) + "," + String(dst) + "," +
                 String(id) + "," + String(ttl) + "," + text;
    Serial.printf("[Node %d] Relaying packet %d:%d (new TTL=%d)\n", nodeId, src, id, ttl);
    digitalWrite(4, HIGH);
    delay(200);
    digitalWrite(4, LOW);

    // Node 2 broadcasts relayed packet out on Serial1 TX (D19) -> wired to D21
    Serial1.println(fwd);
  }
}

void loop() {
  // Node 1 sends a test emergency message to Node 3 every 6 seconds
  if (millis() - lastSend > 6000) {
    lastSend = millis();
    msgCounter++;
    String pkt = "PKT,1,3," + String(msgCounter) + ",3,Emergency test from Node 1";
    isDuplicate("1:1:" + String(msgCounter));

    Serial.printf("\n[Node 1] Sending: %s\n", pkt.c_str());
    digitalWrite(2, HIGH);
    delay(200);
    digitalWrite(2, LOW);

    // Transmit on Serial2 TX (D22) -> wired to Serial1 RX (D18)
    Serial2.println(pkt);
  }

  // Serial1 RX (D18) feeds Node 2 (the middle relay)
  if (Serial1.available()) {
    String incoming = Serial1.readStringUntil('\n');
    processNodePacket(2, incoming);
  }

  // Serial2 RX (D21) receives Node 2's broadcast for both Node 1 (echo) and Node 3 (target)
  if (Serial2.available()) {
    String airPacket = Serial2.readStringUntil('\n');
    processNodePacket(1, airPacket);
    processNodePacket(3, airPacket);
  }
}