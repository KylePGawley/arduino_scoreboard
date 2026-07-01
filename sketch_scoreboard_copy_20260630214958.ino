#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

const char* ssid = "GawleyGeezy2.4ghz";
const char* password = "digerooni";

const char* url = "https://site.api.espn.com/apis/site/v2/sports/baseball/mlb/scoreboard?dates=20260630&limit=30";
void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  http.begin(client, url);
  http.useHTTP10(true);

  int httpCode = http.GET();

  if (httpCode > 0) {
    String payload = http.getString();

    int pos = 0;
    while (true) {
      int eventStart = payload.indexOf("\"shortName\":\"", pos);
      if (eventStart == -1) break;

      eventStart += 13;
      int eventEnd = payload.indexOf("\"", eventStart);
      String shortName = payload.substring(eventStart, eventEnd);

      if (shortName.indexOf(" @ ") == -1) {
        pos = eventEnd;
        continue;
      }

      // Get home score
      int homeScoreStart = payload.indexOf("\"score\":\"", eventEnd);
      if (homeScoreStart == -1) break;
      homeScoreStart += 9;
      int homeScoreEnd = payload.indexOf("\"", homeScoreStart);
      String homeScore = payload.substring(homeScoreStart, homeScoreEnd);

      // Get away score
      int awayScoreStart = payload.indexOf("\"score\":\"", homeScoreEnd);
      if (awayScoreStart == -1) break;
      awayScoreStart += 9;
      int awayScoreEnd = payload.indexOf("\"", awayScoreStart);
      String awayScore = payload.substring(awayScoreStart, awayScoreEnd);

      // Get status
      int detailStart = payload.indexOf("\"shortDetail\":\"", awayScoreEnd);
      if (detailStart == -1) break;
      detailStart += 15;
      int detailEnd = payload.indexOf("\"", detailStart);
      String detail = payload.substring(detailStart, detailEnd);

      Serial.print(shortName);
      Serial.print(" ");
      Serial.print(homeScore);
      Serial.print("-");
      Serial.print(awayScore);
      Serial.print(" | ");
      Serial.println(detail);

      pos = detailEnd;
    }

  } else {
    Serial.println("HTTP error: ");
    Serial.println(httpCode);
  }

  http.end();
}

void loop() {
}