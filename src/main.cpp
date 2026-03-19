#include <Arduino.h>
#include <WiFi.h> 
#include <WebServer.h> 
#include "webpage.h"  // Include the header with web pages

// SSID & Password 
const char* ssid = "*****";  // Enter your SSID here 
const char* password = "*****";  //Enter your Password here 

// AP mode credentials
const char* ap_ssid = "ESP32_Config_AP";
const char* ap_password = "12345678";

WebServer server(80);  // Object of WebServer(HTTP port, 80 is defult) 

// Variables for connection timeout
unsigned long connectionStartTime;
const unsigned long connectionTimeout = 30000; // 30 seconds timeout
bool apModeActive = false;

// Handle root url (/) 
void handle_root() { 
  server.send(200, "text/html", JAVASCRIPT_PAGE);  // Siempre muestra el quiz
}

// Handle JavaScript page
void handle_javascript() {
  server.send(200, "text/html", JAVASCRIPT_PAGE);
}

void startAPMode() {
  Serial.println("");
  Serial.println("¡Tiempo de conexión agotado! Iniciando modo Access Point...");
  
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ap_ssid, ap_password);
  
  IPAddress IP = WiFi.softAPIP();
  Serial.print("IP del AP: ");
  Serial.println(IP);
  
  // Configure routes for AP mode
  server.on("/", handle_root);
  server.on("/javascript", handle_javascript);
  
  server.begin();
  Serial.println("Servidor HTTP iniciado en modo AP");
  Serial.print("Conéctate a la WiFi: ");
  Serial.println(ap_ssid);
  Serial.print("Contraseña: ");
  Serial.println(ap_password);
  Serial.print("Abre el navegador y ve a: http://");
  Serial.println(IP);
  
  apModeActive = true;
}

void setup() { 
  Serial.begin(115200); 
  Serial.println("Conectando a la red WiFi: "); 
  Serial.println(ssid); 
  
  // Record the start time of connection attempt
  connectionStartTime = millis();
  
  // Connect to your wi-fi modem 
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password); 
  
  // Check wi-fi is connected to wi-fi network with timeout
  Serial.print("Conectando a WiFi");
  while (WiFi.status() != WL_CONNECTED) { 
    delay(1000); 
    Serial.print("."); 
    
    // Check if timeout has been reached
    if (millis() - connectionStartTime >= connectionTimeout) {
      Serial.println("\n¡Tiempo de conexión agotado!");
      break;
    }
  } 
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println(""); 
    Serial.println("¡WiFi conectado correctamente!"); 
    Serial.print("IP asignada: "); 
    Serial.println(WiFi.localIP());  //Show ESP32 IP on serial 
    
    // Configure routes for Station mode
    server.on("/", handle_root); 
    server.on("/javascript", handle_javascript);
    
    server.begin(); 
    Serial.println("Servidor HTTP iniciado en modo Station");
    Serial.print("Abre el navegador y ve a: http://");
    Serial.println(WiFi.localIP());
    apModeActive = false;
  } else {
    startAPMode();
  }
  
  delay(100);  
} 

void loop() { 
  server.handleClient(); 
  
  // Check if connection is lost in Station mode and switch to AP
  if (!apModeActive && WiFi.status() != WL_CONNECTED) {
    Serial.println("¡Conexión WiFi perdida!");
    delay(1000);
    startAPMode();
  }
}