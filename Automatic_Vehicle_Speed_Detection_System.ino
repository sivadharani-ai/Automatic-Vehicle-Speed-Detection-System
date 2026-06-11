#include <Wire.h>

#include <LiquidCrystal_I2C.h>

 

// ADXL345 I2C Address

#define ADXL345_I2C_ADDRESS 0x53

LiquidCrystal_I2C lcd(0x27, 16, 2);

 

int ms, speed, z, S, s1, count, v, G, j;

int l2 = 2;

String rec;

char rec1;

#include <HTTPClient.h>

#include <WiFi.h>

#include <ArduinoJson.h>

 

String sensor1_status;

String sensor2_status;

String sensor3_status;

String sensor4_status;

String sensor5_status;

String sensor6_status;

String sensor7_status;

String sensor8_status;

String lattitude_1;

String longitude_1;

String sms_status;

void setup() {

 lcd.begin(16, 2);

 Serial.begin(9600);

 Serial1.begin(9600, SERIAL_8N1, 26, 25);

 pinMode(l2, OUTPUT);

 pinMode(12, OUTPUT);

 pinMode(34, INPUT);

 analogWrite(12, 0);

 // Initialize ADXL345

 

 lcd.init();

 lcd.backlight();

 WiFi.begin("iotbegin291", "iotbegin291");  //WiFi connection

 while (WiFi.status() != WL_CONNECTED) {

   lcd.setCursor(0, 0);

   lcd.print("Connecting to  ");

   lcd.setCursor(0, 1);

   lcd.print(" iotbegin291");

   Serial.println("Waiting for Wi-Fi connection");

 }

 

 lcd.setCursor(0, 0);

 lcd.print("  VEHICLE  SPEED       ");

 lcd.setCursor(0, 1);

 lcd.print("  MONITORING   ");

 delay(1000);

 delay(3000);

 lcd.clear();

}

void loop() {

 

 if (Serial.available() > 0) {

   rec = Serial.readString();

   Serial.println(rec);

   if (rec == "530263A6FE6A") {

     speed = 40;

     z = 1;

     S = 1;

     lcd.setCursor(0, 0);

     lcd.print(" ANIMAL ZONE ");

   }

   if (rec == "540051BD56EE") {

     speed = 60;

     z = 2;

     S = 1;

     lcd.setCursor(0, 0);

     lcd.print(" SCHOOL ZONE ");

   }

   if (rec == "5400518AA02F") {

     speed = 70;

     z = 3;

     S = 1;

     lcd.setCursor(0, 0);

     lcd.print(" TRAFFIC ZONE ");

   }

 }

 if (((S == 1))) {

   sensor1_status = " TN 57 A 2110 ";

   ms = analogRead(34) / 40.95;

   if (ms > 0) {

 

     analogWrite(12, (ms * 2.55));

     lcd.setCursor(0, 1);

     lcd.print("TS:");

     lcd.print(speed);

     lcd.print("  ");

     lcd.setCursor(8, 1);

     lcd.print("AS:");

     lcd.print(ms);

     lcd.print("  ");

     if (z == 1) {

       if (ms > 40) {

         sensor2_status = "ANIMAL ZONE ";

         sensor3_status = String(speed) + " km/hr";

         sensor4_status = String(ms) + " km/hr OVER SPEED ";

         location();

         iot();

         digitalWrite(l2, HIGH);

         delay(2000);

         digitalWrite(l2, LOW);

       }

     } else if (z == 2) {

 

       if (ms > 60) {

         sensor2_status = "SCHOOL ZONE  ";

         sensor3_status = String(speed) + " km/hr";

         sensor4_status = String(ms) + " km/hr OVER SPEED ";

         location();

         iot();

         digitalWrite(l2, HIGH);

         delay(2000);

         digitalWrite(l2, LOW);

       }

     } else if (z == 3) {

       if (ms > 70) {

         sensor2_status = "TRAFFIC ZONE  ";

         sensor3_status = String(speed) + " km/hr";

         sensor4_status = String(ms) + " km/hr OVER SPEED ";

         location();

         iot();

         digitalWrite(l2, HIGH);

         delay(2000);

         digitalWrite(l2, LOW);

       }

     }

   }

 } else {

    ms = analogRead(34) / 40.95;

     analogWrite(12, (ms * 2.55));

           lcd.setCursor(0, 0);

     lcd.print("                ");

 

     lcd.setCursor(0, 1);

     lcd.print("TS:");

     lcd.print(speed);

     lcd.print("  ");

     lcd.setCursor(8, 1);

     lcd.print("AS:");

     lcd.print(ms);

     lcd.print("  ");

 }

}

 

void iot() {

 

 if (WiFi.status() == WL_CONNECTED) {

   DynamicJsonDocument jsonBuffer(JSON_OBJECT_SIZE(3) + 300);

   JsonObject root = jsonBuffer.to<JsonObject>();

 

   root["sensor1"] = sensor1_status;

   root["sensor2"] = sensor2_status;

   root["sensor3"] = sensor3_status;

   root["sensor4"] = sensor4_status;

   root["sensor5"] = sensor5_status;

   root["sensor6"] = sensor6_status;

   root["sensor7"] = sensor7_status;

   root["sensor8"] = sensor8_status;

   root["sms"] = sms_status;

   String json;

   serializeJson(jsonBuffer, json);

   if (sensor1_status != "null") {

     HTTPClient http;                                  //Declare object of class HTTPClient

     http.begin("http://iotbegineer.com/api/sensors");  //Specify request destination

     http.addHeader("username", "iotbegin291");        //Specify content-type header

     http.addHeader("Content-Type", "application/json");

     int httpCode = http.POST(json);    //Send the request

     String payload = http.getString();  //Get the response payload

     http.end();

     sensor5_status = "                                  ";

   }

 } else {

   Serial.println("Error in WiFi connection");

 }

}

void location() {

 HTTPClient http;

 http.begin("http://iotbegineer.com/api/locations");  //Specify request destination

 http.addHeader("username", "iotbegin291");          //Specify content-type header

 int httpCode_string = http.GET();

 String payload_string = http.getString();  //Get the response payload

 http.end();                               //Close connection

 

 StaticJsonDocument<300> parseserial_string;

 deserializeJson(parseserial_string, payload_string);

 JsonObject serial_string = parseserial_string["data"][0];

 String lattitude = serial_string["latitude"];

 String longitude = serial_string["longitude"];

 

 

 sensor5_status = lattitude_1 + longitude_1;

}

 