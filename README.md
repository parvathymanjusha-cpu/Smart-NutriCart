 # Smart Nutri Cart v3.0
 An IoT-enabled, health-conscious shopping assistant built during Hackher 2026 at Mar Athanasius College of Engineering (MACE).
 # Project Overview
 Smart Nutri Cart is a hardware-software prototype designed to assist shoppers with chronic health conditions (such as Diabetes, Cholesterol, or Hypertension) in making safe grocery choices.Instead of reading complex nutritional labels, users set their health profile and severity level on the device. When a product is scanned via a mobile phone, the cart instantly analyzes the item against the user's restrictions and displays whether the item is Recommended—offering healthier local alternatives if it isn't.
 # 🌟 Key Features
 Multi-Level Health Profiling: Choose specific health concerns (Diabetes, Cholesterol, Hypertension).
 Severity-Based Filtering: Configurable severity levels (Mild, Moderate, Severe) that adjust nutritional thresholds dynamically.
 Multi-Concern Stacking: Add multiple health conditions sequentially before scanning.
 IoT Mobile-Scanner Bridge: Uses a mobile phone as a barcode scanner, transmitting product data to the ESP32 via a local WiFi server (HTTP GET).
 Healthy Substitute Engine: Recommends healthier Indian food alternatives (e.g., Moong Dal over Maggi, Roasted Chana over Chips) when a scanned item is flagged as unsafe.
 State Machine Menu System: Smooth, bug-free LCD interface navigation powered by a custom C++ finite-state machine.
 # 🛠️ Tech Stack & Hardware Components
 HardwareMicrocontroller: ESP32 (Dual-Core, WiFi enabled)
 Display: 16x2 RG1602A LCD (I2C interface, Address 0x27)
 Controls: 4-Button Tactile Matrix (Pull-up inputs)
 Power Source: 5V DC / Portable Power Bank
 Software & LibrariesFramework: Arduino C++ (Wire.h, WiFi.h, LiquidCrystal_I2C.h)
 Communication Protocol: HTTP Web Server on Access Point (NutriCart_AP)
 # 🕹️ System Navigation & Menu Logic   
 [ BUTTON 4: START ]
            │
            ▼
   ┌─────────────────┐
   │ Select Concern  │ ──► Button 1: Diabetes | Button 2: Cholesterol | Button 3: Hypertension
   └─────────────────┘
            │
            ▼
   ┌─────────────────┐
   │ Select Severity │ ──► Button 1: Mild | Button 2: Moderate | Button 3: Severe
   └─────────────────┘
            │
            ▼
   ┌─────────────────┐
   │ Next Action     │ ──► Button 1: Add Another Concern
   └─────────────────┘     Button 2: Ready to Scan
            │
            ▼
   ┌─────────────────┐
   │  SCANNING MODE  │ ──► Receives barcode via WiFi -> Displays Recommendation / Alternative
   └─────────────────┘
            │
  [ BUTTON 4: EXIT ] ──► Displays "THANK YOU COME AGAIN" -> Resets Device
# 🚀 Getting Started
1. Circuit Connections
ESP32 
PinComponent Connection
GPIO 21 (SDA)LCD 
SDAGPIO 22 
(SCL)LCD SCLGPIO 2Button 1 (Diabetes / Mild / Add Concern)GPIO 4Button 2 (Cholesterol / Moderate / Start Scan)GPIO 18Button 3 (Hypertension / Severe)GPIO 5Button 4 (Start / Exit / Reset)
2. Software Installation
Open Arduino IDE and install the ESP32 Board Package.Install the LiquidCrystal_I2C library via the Library Manager.Clone this repository:Bashgit clone https://github.com/your-username/smart-nutri-cart.git
Upload SmartNutriCart.ino to your ESP32 board.
3. UsagePower on the ESP32 and connect your phone to the WiFi AP:SSID: NutriCart_APPassword: password123Press Button 4 on the unit to display "NAMASTE" and begin setup.Select your health concern and severity level using Buttons 1–3.Once in Scanning... mode, send scanned barcode data from your phone using an HTTP shortcut or browser request:Plaintexthttp://192.168.4.1/scan?barcode=YOUR_BARCODE_HERE
View the real-time verdict on the LCD display!
# 🏆 Hackathon Journey & AchievementsEvent: 
18-Hour Women-Only Hackathon (Hackher 2026)Organizers: IEEE MACE SB & IEEE WIEVenue: Mar Athanasius College of Engineering (MACE), KothamangalamDate: January 16–17, 2026
# Achievement: 
Shortlisted in the Top 30 Teams out of 90+ competing teams!
Note on Prototype Evolution: Built during an intensive 18-hour sleepless development sprint as first-year B.Tech students. While initial analysis revealed that current open-source API implementations face patenting constraints, our team is actively evolving the project toward custom-mapped proprietary data and AI-driven analysis.
# 🔮 Future Roadmap[ ]
Transition from 16x2 LCD to a Touchscreen GUI.[ ]
Implement an on-device AI algorithm for custom dietary impact scoring.[ ]
Expand the local database of unbranded regional Indian products.[ ] 
Design a compact, custom PCB and a universal clip-on mount for shopping carts.
# 👥 The Team
Parvathy M. (1st Year, ECE)
Gaurinandana (1st Year, ECE)
Nile V. Sajan (1st Year, ECE)
Thanusree S. N. (1st Year, ECE)
Developed with grit, caffeine, and zero sleep at MACE Hackher 2026!

# Images 
  
   <img width="1204" height="1600" alt="WhatsApp Image 2026-10-15 at 02 54 48" src="https://github.com/user-attachments/assets/4e598627-1f18-4ac4-8331-6b36655fa188" />
<img width="832" height="1176" alt="WhatsApp Image 2026-10-15 at 02 57 28" src="https://github.com/user-attachments/assets/aa95caa2-7fb2-4bce-9d4f-89dd73e6ea18" />
