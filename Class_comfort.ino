  #define BLYNK_TEMPLATE_ID "TMPL3JZUmdLZt"
  #define BLYNK_TEMPLATE_NAME "Classroom Comfort Index"
  #define BLYNK_AUTH_TOKEN "44b77zfb3XzT6tK3DfkgAdul8ZLmaE8v"
  #define BLYNK_PRINT Serial

  #include <WiFi.h>
  #include <BlynkSimpleEsp32.h>
  #include <DHT.h>

  // ---- YOUR SETTINGS ----
  char ssid[] = "Vedant's M12";
  char pass[] = "12345678";

  // ---- PIN SETUP ----
  #define DHTPIN 5
  #define DHTTYPE DHT11
  #define LDR_PIN 35

  #define SWITCH1_PIN 32    // GPIO 26 → V4
  #define SWITCH2_PIN 33    // GPIO 27 → V5

  DHT dht(DHTPIN, DHTTYPE);
  BlynkTimer timer;

  float lastTemp = NAN;
  float lastHum = NAN;

  // ---- COMFORT SCORE FUNCTION ----
  float calcScore(float value, float idealMin, float idealMax) {
    if (value >= idealMin && value <= idealMax) return 10.0;
    float distMin = abs(value - idealMin);
    float distMax = abs(value - idealMax);
    float dist = min(distMin, distMax);
    float score = 10.0 - (dist * 0.5);
    return max(0.0f, score);
  }

  // ---- BLYNK SWITCH 1 (V4 → GPIO 26) ----
  BLYNK_WRITE(V4) {
    int state = param.asInt();
    digitalWrite(SWITCH1_PIN, state);
    Serial.print("Switch 1: ");
    Serial.println(state ? "ON" : "OFF");
  }

  // ---- BLYNK SWITCH 2 (V5 → GPIO 27) ----
  BLYNK_WRITE(V5) {
    int state = param.asInt();
    digitalWrite(SWITCH2_PIN, state);
    Serial.print("Switch 2: ");
    Serial.println(state ? "ON" : "OFF");
  }

  // ---- MAIN SENSOR + UPLOAD FUNCTION ----
  void sendData() {
    float temp = dht.readTemperature();
    float hum  = dht.readHumidity();

    int rawLight = analogRead(LDR_PIN);
    float light = map(rawLight, 0, 4095, 100, 0);

    if (!Blynk.connected()) {
      Serial.println("Blynk is not connected. Skipping upload.");
      return;
    }

    if (isnan(temp) || isnan(hum)) {
      Serial.println("DHT11 read failed!");
      temp = lastTemp;
      hum = lastHum;
    } else {
      lastTemp = temp;
      lastHum = hum;
    }

    // Comfort scores. Use 0 for DHT values until the first valid reading arrives.
    float safeTemp = isnan(temp) ? 0 : temp;
    float safeHum = isnan(hum) ? 0 : hum;
    float tScore = calcScore(safeTemp, 22, 26);
    float hScore = calcScore(safeHum, 40, 60);
    float lScore = constrain(light / 10.0, 0.0, 10.0);

    float comfortIndex = (tScore + hScore + lScore) / 3.0;

    // Send to Blynk
    Blynk.virtualWrite(V0, safeTemp);
    Blynk.virtualWrite(V1, safeHum);
    Blynk.virtualWrite(V2, light);
    Blynk.virtualWrite(V3, comfortIndex);

    // Print to Serial Monitor
    Serial.print("Uploaded to Blynk -> ");
    Serial.print("V0 Temp: "); Serial.print(safeTemp);
    Serial.print(" | Hum: "); Serial.print(safeHum);
    Serial.print(" | Light: "); Serial.print(light);
    Serial.print(" | Comfort Score: "); Serial.println(comfortIndex);
  }

  void connectToWiFi() {
    Serial.print("Connecting to WiFi: ");
    Serial.println(ssid);

    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, pass);

    unsigned long startAttemptTime = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 15000) {
      delay(500);
      Serial.print(".");
    }

    Serial.println();
    if (WiFi.status() == WL_CONNECTED) {
      Serial.print("WiFi connected. IP: ");
      Serial.println(WiFi.localIP());
    } else {
      Serial.println("WiFi connection failed. Check SSID/password/hotspot band.");
    }
  }

  void connectToBlynk() {
    if (WiFi.status() != WL_CONNECTED) {
      connectToWiFi();
    }

    if (WiFi.status() == WL_CONNECTED && !Blynk.connected()) {
      Serial.println("Connecting to Blynk...");
      Blynk.connect(5000);

      if (Blynk.connected()) {
        Serial.println("Blynk connected.");
        Blynk.syncVirtual(V4, V5);
      } else {
        Serial.println("Blynk connection failed. Check auth token/template/datastreams.");
      }
    }
  }

  void setup() {
    Serial.begin(115200);
    delay(1000);
    dht.begin();

    // Set switch pins as OUTPUT
    pinMode(SWITCH1_PIN, OUTPUT);
    pinMode(SWITCH2_PIN, OUTPUT);
    digitalWrite(SWITCH1_PIN, LOW);
    digitalWrite(SWITCH2_PIN, LOW);

    connectToWiFi();
    Blynk.config(BLYNK_AUTH_TOKEN);
    connectToBlynk();

    timer.setInterval(2000L, sendData);
    timer.setInterval(10000L, connectToBlynk);
  }

  void loop() {
    Blynk.run();
    timer.run();
  }
