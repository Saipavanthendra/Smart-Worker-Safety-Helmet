#include <ESP8266WiFi.h>
#include <FirebaseArduino.h>
#include <dht.h>

#define WIFI_SSID "YOUR_WIFI_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

#define FIREBASE_HOST "YOUR_DATABASE_HOST"
#define FIREBASE_AUTH "YOUR_DATABASE_SECRET"

#define DHT11_PIN D1
#define TRIG_PIN D5
#define ECHO_PIN D6
#define BUZZER_PIN D0
#define GAS_PIN D7
#define BUTTON_PIN D2

dht DHT;

bool previousButtonState = HIGH;
int messageCount = 0;

float getDistance() {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);

    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    long duration = pulseIn(ECHO_PIN, HIGH, 30000);

    if (duration == 0) return -1;

    return duration / 58.2;
}

void setup() {
    Serial.begin(9600);

    pinMode(GAS_PIN, INPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    digitalWrite(BUZZER_PIN, HIGH);

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nWiFi Connected");

    Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
}

void loop() {
    DHT.read11(DHT11_PIN);

    float temperature = DHT.temperature;
    float humidity = DHT.humidity;
    float distance = getDistance();

    bool gasDetected = digitalRead(GAS_PIN) == LOW;
    bool obstacleDetected = distance > 0 && distance < 50;

    // Local warning
    digitalWrite(
        BUZZER_PIN,
        (gasDetected || obstacleDetected) ? LOW : HIGH
    );

    // Sensor readings
    Firebase.setFloat("INDUSTRY_GAS/TEMP", temperature);
    Firebase.setFloat("INDUSTRY_GAS/HUMIDITY", humidity);
    Firebase.setFloat("INDUSTRY_GAS/DISTANCE", distance);

    Firebase.setBool("INDUSTRY_GAS/GAS", gasDetected);
    Firebase.setBool("INDUSTRY_GAS/OBSTACLE", obstacleDetected);

    // Manual emergency message
    bool buttonState = digitalRead(BUTTON_PIN);

    if (buttonState == LOW && previousButtonState == HIGH) {
        messageCount++;
        Firebase.setInt("INDUSTRY_GAS/MSG", messageCount);
    }

    previousButtonState = buttonState;

    if (Firebase.failed()) {
        Serial.println(Firebase.error());
    }

    delay(2000);
}
