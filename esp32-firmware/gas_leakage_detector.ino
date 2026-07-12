#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <SPIFFS.h>
#include <ESP_Mail_Client.h>
#include "secrets.h"   // WiFi + email credentials live here, NOT in this file

#define SMTP_HOST "smtp.gmail.com"
#define SMTP_PORT 465
#define RECIPIENT_EMAIL "jannatunasma7@gmail.com"

const int gasSensorPin = 35;
const int buzzerPin = 26;
const int ledPin = 33;
const int gasThreshold = 500;

bool alertSent = false;

SMTPSession smtp;
AsyncWebServer server(80);

void sendEmailAlert(int gasValue) {
  SMTP_Message message;
  message.sender.name = "Gas Detector";
  message.sender.email = AUTHOR_EMAIL;
  message.subject = "⚠️ Gas Leak Alert from ESP32";
  message.addRecipient("User", RECIPIENT_EMAIL);

  String body = "🚨 Gas level exceeded threshold!\nCurrent value: " + String(gasValue);
  message.text.content = body.c_str();

  ESP_Mail_Session session;
  session.server.host_name = SMTP_HOST;
  session.server.port = SMTP_PORT;
  session.login.email = AUTHOR_EMAIL;
  session.login.password = AUTHOR_PASSWORD;
  session.login.user_domain = "";

  smtp.debug(1);

  if (!smtp.connect(&session)) {
    Serial.println("❌ SMTP connection failed");
    return;
  }

  if (!MailClient.sendMail(&smtp, &message)) {
    Serial.println("❌ Email failed: " + smtp.errorReason());
  } else {
    Serial.println("✅ Email sent!");
  }

  smtp.closeSession();
}

void setup() {
  Serial.begin(115200);
  pinMode(gasSensorPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);
  digitalWrite(ledPin, LOW);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ WiFi connected!");
  Serial.print("📶 IP address: ");
  Serial.println(WiFi.localIP());

  if (!SPIFFS.begin(true)) {
    Serial.println("❌ SPIFFS mount failed");
    return;
  }

  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(SPIFFS, "/index.html", "text/html");
  });

  server.on("/gas", HTTP_GET, [](AsyncWebServerRequest *request){
    int gasValue = analogRead(gasSensorPin);
    request->send(200, "text/plain", String(gasValue));
  });

  server.begin();
}

void loop() {
  int gasValue = analogRead(gasSensorPin);
  Serial.println("Gas Value: " + String(gasValue));

  if (gasValue > gasThreshold && !alertSent) {
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(ledPin, HIGH);
    sendEmailAlert(gasValue);
    alertSent = true;
  }
  else if (gasValue <= gasThreshold) {
    digitalWrite(buzzerPin, LOW);
    digitalWrite(ledPin, LOW);
    alertSent = false;
  }

  delay(2000);
}
