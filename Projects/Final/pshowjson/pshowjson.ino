#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <LiquidCrystal.h>

// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(13, 14, 27, 26, 25, 33);

const char* ssid = "EZConnect";
const char* password = "RBx469nVe9";

void setup() {
  lcd.begin(16, 2);
  lcd.clear();

  // Serial.begin(115200);
  // WiFi.begin(ssid, password);
  // Serial.print("Connecting to WiFi");

  // while (WiFi.status() != WL_CONNECTED) {
  //   Serial.print(".");
  //   delay(500);
  // }
  // Serial.println("\nConnected to the WiFi network");
  // Serial.print("IP address: ");
  // Serial.println(WiFi.localIP());

  
  Serial.begin(115200);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  HTTPClient http;

  http.begin("https://pokemonshowdown.com/users/waffle04.json");

  int httpCode = http.GET();

  if (httpCode == HTTP_CODE_OK) {
    String response = http.getString();

    Serial.println("Server response:");
    Serial.println(response);

    JsonDocument doc;

    DeserializationError error =
        deserializeJson(doc, response);

    if (!error) {
      double elo = doc["ratings"]["gen7ou"]["elo"];

      Serial.print("ELO: ");
      Serial.println(elo, 13);

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("FORMAT: gen7ou");
      lcd.setCursor(0, 1);
      lcd.print("ELO: ");
      lcd.print(String(round(elo)));
    } else {
      Serial.print("JSON parsing failed: ");
      Serial.println(error.c_str());
    }
  }

  http.end();
}

void loop() {

  // if(WiFi.status() == WL_CONNECTED) {
  //   long rnd = random(1,10);
  //   HTTPClient client;
  //   // client.begin("https://jsonplaceholder.typicode.com/posts/1/comments?id=" + String(rnd));
  //   client.begin("https://pokemonshowdown.com/users/waffle04.json");
  //   int httpCode = client.GET();

  //   if (httpCode == HTTP_CODE_OK) {
  //     // String payload = client.getString();
  //     // Serial.println("\nStatuscode: " + String(httpCode));
  //     // Serial.println(payload);

  //     // char json[500];
  //     // payload.replace(" ", "");
  //     // payload.replace("\n", "");
  //     // payload.trim();
  //     // payload.remove(0,1);
  //     // payload.toCharArray(json, 500);

  //     lcd.clear();
  //     lcd.setCursor(0, 0);
  //     lcd.print("gen7ou");
  //     lcd.setCursor(0, 1);

  //     JsonDocument doc;
  //     DeserializationError error =
  //       deserializeJson(doc, client.getStream());
  //     if(!error) {
  //       double elo  = doc["ratings"]["gen7ou"]["elo"];
  //       int simpleElo = round(elo);

  //       lcd.print(String(simpleElo));
  //     } else {
  //       lcd.print("Error");
  //     }
  //     // int id = doc["id"];
  //     // const char* email = doc["email"];

  //     // Serial.println(String(id) + " - " + String(email) + "\n");

  //     // Serial.println(doc);

  //     client.end();
  //   }

  // } else {
  //   Serial.println("Error on HTTP request");
  // }
  //   delay(10000);
  
}
