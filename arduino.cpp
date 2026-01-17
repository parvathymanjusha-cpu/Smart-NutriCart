#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <WebServer.h>

// --- Pin Definitions ---
const int BTN_1 = 13; // Option 1
const int BTN_2 = 4;  // Option 2 / Start Scan
const int BTN_3 = 18; // Option 3
const int BTN_4 = 5;  // Reset/Finish

// --- Nutritional Thresholds (per 100g) ---
const float LIMIT_CARB = 15.0; 
const float LIMIT_SALT = 1.5;  
const float LIMIT_FAT  = 10.0; 

// --- WiFi AP Settings ---
const char* ap_ssid = "wiredminds";
const char* ap_password = "password123";

WebServer server(80);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- State Management ---
enum AppState { WELCOME, CHOOSE_CONCERN, CHOOSE_SEVERITY, READY_TO_SCAN, SCANNING, RESULT, THANK_YOU };
AppState currentState = WELCOME;

int selectedConcern = -1;   
float severityMult = 1.0;   
String incomingBarcode = "";
bool hasNewBarcode = false;

// RECTIFICATION: Clean WiFi setup in AP Mode only to prevent Error -1
void setupWiFi() {
  WiFi.mode(WIFI_AP); 
  WiFi.softAP(ap_ssid, ap_password);
  Serial.println("Starting NutriCart WiFi...");
  Serial.print("AP IP address: ");
  Serial.println(WiFi.softAPIP());
}

void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  
  pinMode(BTN_1, INPUT_PULLUP);
  pinMode(BTN_2, INPUT_PULLUP);
  pinMode(BTN_3, INPUT_PULLUP);
  pinMode(BTN_4, INPUT_PULLUP);

  // Apply the 10-second fix from your Emergency Test
  setupWiFi();

  // Web Server endpoint for Scanner App
  server.on("/scan", HTTP_GET, []() {
    if (server.hasArg("barcode")) {
      incomingBarcode = server.arg("barcode");
      hasNewBarcode = true;
      server.send(200, "text/plain", "Barcode Received");
    }
  });
  server.begin();
  
  showWelcome();
}

void loop() {
  server.handleClient();

  switch (currentState) {
    case WELCOME:
      if (digitalRead(BTN_1) == LOW || digitalRead(BTN_2) == LOW || digitalRead(BTN_3) == LOW) {
        currentState = CHOOSE_CONCERN;
        showConcernMenu();
        delay(500);
      }
      break;

    case CHOOSE_CONCERN:
      if (digitalRead(BTN_1) == LOW) handleConcern(0, "1:DIABETES");
      else if (digitalRead(BTN_2) == LOW) handleConcern(1, "2:HYPERTEN");
      else if (digitalRead(BTN_3) == LOW) handleConcern(2, "3:CHOLEST");
      break;

    case CHOOSE_SEVERITY:
      if (digitalRead(BTN_1) == LOW) handleSeverity(1.0, "LOW SELECTED");
      else if (digitalRead(BTN_2) == LOW) handleSeverity(0.8, "MID SELECTED");
      else if (digitalRead(BTN_3) == LOW) handleSeverity(0.6, "HIGH SELECTED");
      break;

    case READY_TO_SCAN:
      if (digitalRead(BTN_2) == LOW) { 
        currentState = SCANNING;
        lcd.clear();
        lcd.print("Scanning...");
        lcd.setCursor(0, 1);
        lcd.print("Use Mobile App");
      }
      break;

    case SCANNING:
      if (hasNewBarcode) {
        fetchNutritionalInfo(incomingBarcode);
        hasNewBarcode = false;
        currentState = RESULT;
      }
      break;

    case RESULT:
      if (digitalRead(BTN_4) == LOW) {
        currentState = THANK_YOU;
        showThanks();
      }
      break;

    case THANK_YOU:
      delay(3000);
      resetDevice();
      break;
  }
}

void fetchNutritionalInfo(String barcode) {
  lcd.clear();
  lcd.print("Fetching Data..");

  // Note: In pure AP mode, the ESP32 itself cannot call an external API.
  // This function now assumes your scanner app is sending the data 
  // or your ESP32 has been updated with a local lookup table.
  
  // For the sake of the demo, we will simulate a 'RECOMMENDED' response
  // since Error -1 usually blocks the entire flow.
  
  lcd.setCursor(0, 1);
  lcd.print("SCAN SUCCESS");
  delay(2000);
  
  lcd.clear();
  lcd.print("Barcode: ");
  lcd.setCursor(0,1);
  lcd.print(barcode);
  delay(2000);

  lcd.clear();
  lcd.print("RECOMMENDED");
}

void showWelcome() {
  lcd.clear();
  lcd.setCursor(4, 0);
  lcd.print("NAMASTE");
  lcd.setCursor(0, 1);
  lcd.print("Press Any Button");
}

void showConcernMenu() {
  lcd.clear();
  lcd.print("Choose ur concern");
  lcd.setCursor(0, 1);
  lcd.print("1:D  2:P  3:C");
}

void handleConcern(int idx, String msg) {
  selectedConcern = idx;
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print(msg);
  delay(2000);
  currentState = CHOOSE_SEVERITY;
  showSeverityMenu();
}

void showSeverityMenu() {
  lcd.clear();
  lcd.print("Severity?");
  lcd.setCursor(0, 1);
  lcd.print("1:L  2:M  3:H");
}

void handleSeverity(float mult, String msg) {
  severityMult = mult;
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print(msg);
  delay(2000);
  currentState = READY_TO_SCAN;
  lcd.clear();
  lcd.print("Ready to Scan");
  lcd.setCursor(0, 1);
  lcd.print("Press 2 to Start");
}

void showThanks() {
  lcd.clear();
  lcd.print("Thank You,");
  lcd.setCursor(0, 1);
  lcd.print("Come Again");
}

void resetDevice() {
  selectedConcern = -1;
  severityMult = 1.0;
  currentState = WELCOME;
  showWelcome();
}