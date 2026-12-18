/**********************************************************************
  Filename    : WiFi Station
  Description : Connect to your router using ESP8266
  Auther      : www.freenove.com
  Modification: 2022/05/11
**********************************************************************/
#include <ESP8266WiFi.h>
  
const char *ssid_Router     = "SFR_8118"; //Enter the router name
const char *password_Router = "93xqnr2bpb99zfki5abq"; //Enter the router password

void setup(){
  Serial.begin(74880);
  delay(2000);
  Serial.println("Setup start");
  WiFi.begin(ssid_Router, password_Router);
  Serial.println(String("Connecting to ")+ssid_Router);
 while (WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected, IP address: ");
  Serial.println(WiFi.localIP());
  Serial.println("Setup End");
}
 
void loop() {
}
