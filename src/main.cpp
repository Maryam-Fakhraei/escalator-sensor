#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Galaxy S21 FE 5G 1920";
const char* password = "jcph3188";

// Pin definitions
const int PIR_PIN = 15;      
const int EXTERNAL_LED = 4;    
const int BUILTIN_LED = 2;  

// Motion detection variables
bool motionDetected = false;
unsigned long lastBlinkTime = 0;
unsigned long blinkInterval = 500;
bool builtinLedState = false;
unsigned long motionCounter = 0;
String lastMotionTime = "Never"; 
bool detect = false;
bool initialMotionLogged = false;  // Flag to prevent repeated initial motion logs

// Enhanced logging variables
unsigned long lastMotionLogTime = 0;
unsigned long lastNoMotionLogTime = 0;
unsigned long motionLogInterval = 8000;    // Log motion every 8 seconds when continuous
unsigned long noMotionLogInterval = 15000; // Log no-motion status every 15 seconds
bool motionStateChanged = false;           // Track state changes for immediate logging
bool lastMotionState = false;              // Previous motion state

// Web server
WebServer server(80);

// Get current time as string (moved here to be available for logging functions)
String getCurrentTime() {
  unsigned long currentTime = millis();
  unsigned long seconds = currentTime / 1000;
  unsigned long minutes = seconds / 60;
  unsigned long hours = minutes / 60;
  
  seconds = seconds % 60;
  minutes = minutes % 60;
  hours = hours % 24;
  
  return String(hours) + ":" + 
         (minutes < 10 ? "0" : "") + String(minutes) + ":" + 
         (seconds < 10 ? "0" : "") + String(seconds);
}

// Logging utility functions
void printSeparator(char character = '=', int length = 60) {
  for (int i = 0; i < length; i++) {
    Serial.print(character);
  }
  Serial.println();
}

void printHeader(String title) {
  Serial.println();
  printSeparator('=');
  Serial.println("🔥 " + title + " 🔥");
  printSeparator('=');
}

void printSubHeader(String subtitle) {
  printSeparator('-', 40);
  Serial.println("📍 " + subtitle);
  printSeparator('-', 40);
}

void logSystemStatus() {
  Serial.println();
  printSeparator('*', 50);
  Serial.println("📊 SYSTEM STATUS REPORT");
  printSeparator('*', 50);
  Serial.println("⏰ Current Time: " + getCurrentTime());
  Serial.println("🎯 Motion Counter: " + String(motionCounter) + " detections");
  Serial.println("📶 WiFi Status: " + String(WiFi.status() == WL_CONNECTED ? "Connected ✅" : "Disconnected ❌"));
  Serial.println("🌐 IP Address: " + WiFi.localIP().toString());
  Serial.println("⚡ Uptime: " + String(millis() / 1000) + " seconds");
  Serial.println("🔗 Web Interface: http://" + WiFi.localIP().toString());
  printSeparator('*', 50);
}

void logMotionDetected() {
  Serial.println();
  printSeparator('!', 50);
  Serial.println("🚨 MOTION DETECTION EVENT 🚨");
  printSeparator('!', 50);
  Serial.println("📅 Detection Time: " + getCurrentTime());
  Serial.println("🔢 Event Number: #" + String(motionCounter + 1));
  Serial.println("💡 Built-in LED: Stopped Blinking → OFF");
  Serial.println("🔴 External LED: Activated → ON");
  Serial.println("🎯 Action: Person detected, escalator speeding up");
  printSeparator('!', 50);
}

void logMotionContinuous() {
  Serial.println();
  printSeparator('.', 50);
  Serial.println("👤 CONTINUOUS MOTION DETECTED");
  Serial.println("⏰ Time: " + getCurrentTime());
  Serial.println("🔴 External LED: Still ON");
  Serial.println("🎯 Status: Person still present");
  Serial.println("ℹ️  Note: Logging reduced frequency to avoid spam");
  printSeparator('.', 50);
}

void logMotionEnded() {
  Serial.println();
  printSeparator('-', 50);
  Serial.println("✅ MOTION DETECTION ENDED");
  printSeparator('-', 50);
  Serial.println("📅 End Time: " + getCurrentTime());
  Serial.println("🔢 Total Count: " + String(motionCounter) + " detections");
  Serial.println("💡 Built-in LED: Resuming Blink Pattern");
  Serial.println("🔴 External LED: Deactivated → OFF");
  Serial.println("🎯 Action: Person left, escalator slowing down");
  printSeparator('-', 50);
}

void logNoMotionStatus() {
  Serial.println();
  printSeparator('~', 40);
  Serial.println("😴 NO MOTION STATUS");
  Serial.println("⏰ Time: " + getCurrentTime());
  Serial.println("👁️  PIR Sensor: No detection");
  Serial.println("💙 Built-in LED: " + String(builtinLedState ? "Blinking ON" : "Blinking OFF"));
  Serial.println("🎯 Status: Escalator in slow mode");
  printSeparator('~', 40);
}

// Enhanced HTML page template with modern visuals
String generateHTML() {
  String html = "<!DOCTYPE html><html>";
  html += "<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">";
  html += "<meta charset=\"UTF-8\">";
  html += "<link rel=\"icon\" href=\"data:,\">";
  html += "<title>Smart Escalator Motion Sensor</title>";
  
  // Enhanced CSS with animations and modern design
  html += "<style>";
  html += "* { margin: 0; padding: 0; box-sizing: border-box; }";
  html += "body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); min-height: 100vh; padding: 20px; }";
  html += ".container { max-width: 1200px; margin: 0 auto; }";
  
  // Header with gradient and animation
  html += ".header { background: linear-gradient(45deg, #FF6B6B, #4ECDC4, #45B7D1, #96CEB4); background-size: 400% 400%; animation: gradientShift 4s ease infinite; color: white; padding: 30px; margin-bottom: 30px; border-radius: 20px; text-align: center; box-shadow: 0 15px 35px rgba(0,0,0,0.2); }";
  html += ".header h1 { font-size: 2.5em; margin-bottom: 10px; text-shadow: 2px 2px 4px rgba(0,0,0,0.3); }";
  html += ".header p { font-size: 1.2em; opacity: 0.9; }";
  
  // Card grid layout
  html += ".card-grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(300px, 1fr)); gap: 25px; margin-bottom: 30px; }";
  
  // Enhanced cards with glassmorphism
  html += ".card { background: rgba(255,255,255,0.15); backdrop-filter: blur(10px); border: 1px solid rgba(255,255,255,0.2); padding: 30px; border-radius: 20px; box-shadow: 0 8px 32px rgba(0,0,0,0.1); transition: all 0.3s ease; position: relative; overflow: hidden; }";
  html += ".card:hover { transform: translateY(-10px); box-shadow: 0 20px 40px rgba(0,0,0,0.2); }";
  html += ".card::before { content: ''; position: absolute; top: -50%; left: -50%; width: 200%; height: 200%; background: linear-gradient(45deg, transparent, rgba(255,255,255,0.1), transparent); transform: rotate(45deg); transition: all 0.5s; opacity: 0; }";
  html += ".card:hover::before { opacity: 1; top: -100%; left: -100%; }";
  
  // Counter with pulsing animation
  html += ".counter { font-size: 4em; font-weight: bold; background: linear-gradient(45deg, #FF6B6B, #4ECDC4); -webkit-background-clip: text; -webkit-text-fill-color: transparent; background-clip: text; animation: pulse 2s ease-in-out infinite; text-align: center; margin: 20px 0; }";
  
  // Status indicators with colors and icons
  html += ".status-grid { display: grid; gap: 15px; }";
  html += ".status-item { display: flex; align-items: center; justify-content: space-between; padding: 15px; background: rgba(255,255,255,0.1); border-radius: 10px; border-left: 4px solid #4ECDC4; }";
  html += ".status-active { border-left-color: #FF6B6B; background: rgba(255,107,107,0.1); animation: blink 1.5s ease-in-out infinite; }";
  html += ".status-icon { font-size: 1.5em; margin-right: 10px; }";
  html += ".status-text { color: white; font-weight: 500; }";
  html += ".status-value { color: #4ECDC4; font-weight: bold; }";
  html += ".status-active .status-value { color: #FF6B6B; }";
  
  // LED indicators
  html += ".led-indicator { display: inline-block; width: 20px; height: 20px; border-radius: 50%; margin-left: 10px; box-shadow: 0 0 10px rgba(0,0,0,0.3); }";
  html += ".led-on { background: #FF6B6B; box-shadow: 0 0 20px #FF6B6B, 0 0 40px #FF6B6B; animation: glow 1s ease-in-out infinite alternate; }";
  html += ".led-off { background: #555; }";
  html += ".led-blink { background: #4ECDC4; animation: blink 0.5s ease-in-out infinite; }";
  
  // Enhanced buttons
  html += ".btn-container { text-align: center; margin-top: 30px; }";
  html += ".refresh-btn { background: linear-gradient(45deg, #667eea, #764ba2); color: white; padding: 15px 30px; border: none; border-radius: 50px; cursor: pointer; font-size: 1.1em; font-weight: 600; transition: all 0.3s ease; box-shadow: 0 5px 15px rgba(0,0,0,0.2); }";
  html += ".refresh-btn:hover { transform: translateY(-3px); box-shadow: 0 10px 25px rgba(0,0,0,0.3); background: linear-gradient(45deg, #764ba2, #667eea); }";
  html += ".refresh-btn:active { transform: translateY(0); }";
  
  // Progress bar for uptime
  html += ".progress-bar { width: 100%; height: 8px; background: rgba(255,255,255,0.2); border-radius: 4px; margin: 10px 0; overflow: hidden; }";
  html += ".progress-fill { height: 100%; background: linear-gradient(90deg, #4ECDC4, #45B7D1); border-radius: 4px; animation: progressFlow 3s ease-in-out infinite; }";
  
  // Escalator visualization
  html += ".escalator-viz { text-align: center; margin: 20px 0; }";
  html += ".escalator { width: 200px; height: 100px; margin: 0 auto; position: relative; background: linear-gradient(45deg, #ddd, #bbb); border-radius: 10px; overflow: hidden; }";
  html += ".escalator-steps { position: absolute; width: 100%; height: 20px; background: repeating-linear-gradient(90deg, #999 0px, #999 10px, #aaa 10px, #aaa 20px); animation: moveSteps 2s linear infinite; }";
  html += ".escalator-fast .escalator-steps { animation-duration: 0.5s; }";
  html += ".person-icon { font-size: 2em; margin: 10px; animation: bounce 1s ease-in-out infinite; }";
  
  // Animations
  html += "@keyframes gradientShift { 0% { background-position: 0% 50%; } 50% { background-position: 100% 50%; } 100% { background-position: 0% 50%; } }";
  html += "@keyframes pulse { 0%, 100% { transform: scale(1); } 50% { transform: scale(1.05); } }";
  html += "@keyframes blink { 0%, 100% { opacity: 1; } 50% { opacity: 0.3; } }";
  html += "@keyframes glow { 0% { box-shadow: 0 0 20px currentColor; } 100% { box-shadow: 0 0 40px currentColor, 0 0 60px currentColor; } }";
  html += "@keyframes progressFlow { 0%, 100% { transform: scaleX(0.8); } 50% { transform: scaleX(1); } }";
  html += "@keyframes moveSteps { 0% { transform: translateX(-20px); } 100% { transform: translateX(0px); } }";
  html += "@keyframes bounce { 0%, 100% { transform: translateY(0); } 50% { transform: translateY(-10px); } }";
  
  // Responsive design
  html += "@media (max-width: 768px) { .card-grid { grid-template-columns: 1fr; } .header h1 { font-size: 2em; } .counter { font-size: 3em; } }";
  html += "</style>";
  
  // Auto-refresh script
  html += "<script>";
  html += "setInterval(function(){location.reload();}, 5000);";
  html += "document.addEventListener('DOMContentLoaded', function() {";
  html += "  const cards = document.querySelectorAll('.card');";
  html += "  cards.forEach((card, index) => {";
  html += "    setTimeout(() => { card.style.animation = 'fadeInUp 0.6s ease forwards'; }, index * 200);";
  html += "  });";
  html += "});";
  html += "</script>";
  html += "</head>";
  
  html += "<body>";
  html += "<div class=\"container\">";
  
  // Enhanced header
  html += "<div class=\"header\">";
  html += "<h1>🏢 Smart Escalator Control System</h1>";
  html += "<p>Real-time Motion Detection & Monitoring Dashboard</p>";
  html += "</div>";
  
  html += "<div class=\"card-grid\">";
  
  // Motion counter card with escalator visualization
  html += "<div class=\"card\">";
  html += "<h2>🎯 Motion Detection Counter</h2>";
  html += "<div class=\"counter\">" + String(motionCounter) + "</div>";
  html += "<p style=\"color: white; margin-bottom: 20px;\">Total detections since startup</p>";
  html += "<div class=\"escalator-viz\">";
  html += "<div class=\"escalator " + String(detect ? "escalator-fast" : "") + "\">";
  html += "<div class=\"escalator-steps\"></div>";
  html += "</div>";
  html += "<div class=\"person-icon\">" + String(detect ? "🚶‍♂️" : "😴") + "</div>";
  html += "</div>";
  html += "</div>";
  
  // Current status card
  html += "<div class=\"card\">";
  html += "<h2>📊 Current Status</h2>";
  html += "<div class=\"status-grid\">";
  
  html += "<div class=\"status-item " + String(detect ? "status-active" : "") + "\">";
  html += "<div><span class=\"status-icon\">👁️</span><span class=\"status-text\">Motion Status</span></div>";
  html += "<div class=\"status-value\">" + String(detect ? "DETECTED 🚨" : "Clear ✅") + "</div>";
  html += "</div>";
  
  html += "<div class=\"status-item\">";
  html += "<div><span class=\"status-icon\">⏰</span><span class=\"status-text\">Last Motion</span></div>";
  html += "<div class=\"status-value\">" + lastMotionTime + "</div>";
  html += "</div>";
  
  html += "<div class=\"status-item\">";
  html += "<div><span class=\"status-icon\">💙</span><span class=\"status-text\">Built-in LED</span></div>";
  html += "<div class=\"status-value\">" + String(detect ? "OFF" : (builtinLedState ? "ON" : "OFF")) + "<span class=\"led-indicator " + String(detect ? "led-off" : (builtinLedState ? "led-blink" : "led-off")) + "\"></span></div>";
  html += "</div>";
  
  html += "<div class=\"status-item\">";
  html += "<div><span class=\"status-icon\">🔴</span><span class=\"status-text\">External LED</span></div>";
  html += "<div class=\"status-value\">" + String(detect ? "ON" : "OFF") + "<span class=\"led-indicator " + String(detect ? "led-on" : "led-off") + "\"></span></div>";
  html += "</div>";
  
  html += "</div>";
  html += "</div>";
  
  // System information card
  html += "<div class=\"card\">";
  html += "<h2>💻 System Information</h2>";
  html += "<div class=\"status-grid\">";
  
  html += "<div class=\"status-item\">";
  html += "<div><span class=\"status-icon\">📶</span><span class=\"status-text\">WiFi Status</span></div>";
  html += "<div class=\"status-value\">Connected ✅</div>";
  html += "</div>";
  
  html += "<div class=\"status-item\">";
  html += "<div><span class=\"status-icon\">🌐</span><span class=\"status-text\">IP Address</span></div>";
  html += "<div class=\"status-value\">" + WiFi.localIP().toString() + "</div>";
  html += "</div>";
  
  html += "<div class=\"status-item\">";
  html += "<div><span class=\"status-icon\">⚡</span><span class=\"status-text\">Uptime</span></div>";
  html += "<div class=\"status-value\">" + String(millis() / 1000) + "s</div>";
  html += "</div>";
  
  html += "<div class=\"progress-bar\">";
  html += "<div class=\"progress-fill\" style=\"width: " + String((millis() / 1000) % 100) + "%;\"></div>";
  html += "</div>";
  
  html += "</div>";
  html += "</div>";
  
  html += "</div>"; // End card-grid
  
  // Enhanced button
  html += "<div class=\"btn-container\">";
  html += "<button class=\"refresh-btn\" onclick=\"location.reload()\">🔄 Refresh Dashboard</button>";
  html += "<p style=\"color: white; margin-top: 15px; opacity: 0.8;\"><small>⚡ Auto-refreshes every 5 seconds</small></p>";
  html += "</div>";
  
  html += "</div>"; // End container
  html += "</body></html>";
  
  return html;
}

// Handle root web page
void handleRoot() {
  server.send(200, "text/html", generateHTML());
}

// Handle API endpoint for JSON data
void handleAPI() {
  String json = "{";
  json += "\"motionCounter\":" + String(motionCounter) + ",";
  json += "\"motionDetected\":" + String(motionDetected ? 1 : 0) + ",";
  json += "\"lastMotionTime\":\"" + lastMotionTime + "\",";
  json += "\"builtinLedState\":" + String(builtinLedState ? "true" : "false") + ",";
  json += "\"uptime\":" + String(millis() / 1000) + ",";
  json += "\"ipAddress\":\"" + WiFi.localIP().toString() + "\"";
  json += "}";
  
  server.send(200, "application/json", json);
}

// Handle 404 errors
void handleNotFound() {
  server.send(404, "text/plain", "404: Not Found");
}

void setup() {
  // Initialize pins
  pinMode(PIR_PIN, INPUT);
  pinMode(EXTERNAL_LED, OUTPUT);
  pinMode(BUILTIN_LED, OUTPUT);
  digitalWrite(EXTERNAL_LED, LOW);
  digitalWrite(BUILTIN_LED, LOW);
  
  // Initialize serial communication
  Serial.begin(115200);
  delay(1000);
  
  printHeader("ESP32 ESCALATOR MOTION SENSOR SYSTEM");
  Serial.println("🎯 Project: Latent and Real-time Systems Course");
  Serial.println("📋 Description: Smart escalator with PIR motion detection");
  Serial.println("⚙️  Hardware: ESP32 + PIR Sensor + LEDs");
  Serial.println("🔧 Functionality: Slow mode → Fast mode based on motion");
  printSeparator('=');
  
  // Connect to Wi-Fi
  printSubHeader("WIFI CONNECTION PROCESS");
  Serial.print("🔍 Connecting to network: ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    printSubHeader("WIFI CONNECTION SUCCESSFUL");
    Serial.println("📶 WiFi Status: Connected ✅");
    Serial.println("🌐 IP Address: " + WiFi.localIP().toString());
    Serial.println("🔗 MAC Address: " + WiFi.macAddress());
    Serial.println("📱 Web Interface: http://" + WiFi.localIP().toString());
  } else {
    Serial.println();
    Serial.println("❌ WiFi connection failed!");
  }
  
  // Configure web server routes
  server.on("/", handleRoot);
  server.on("/api", handleAPI);
  server.onNotFound(handleNotFound);
  
  // Start web server
  server.begin();
  
  printSubHeader("SYSTEM INITIALIZATION COMPLETE");
  Serial.println("🌐 HTTP Server: Started ✅");
  Serial.println("🎯 Motion Detection: Active ✅");
  Serial.println("💡 LED Control: Ready ✅");
  Serial.println("📊 Logging System: Enhanced ✅");
  
  printHeader("MOTION DETECTION MONITORING STARTED");
  Serial.println("👀 Waiting for motion detection...");
  Serial.println("💙 Built-in LED: Starting blink pattern");
  Serial.println();
}

void loop() {
  // Handle web server requests
  server.handleClient();
  
  // Read PIR sensor
  int pirValue = digitalRead(PIR_PIN);
  unsigned long currentTime = millis();
  
  // Check for motion detection
  if (pirValue == HIGH && !detect) {
    // Motion just started
    detect = true;
    initialMotionLogged = false;  // Reset flag for new motion event
    lastMotionTime = getCurrentTime();
    
    // Log initial motion detection only once
    if (!initialMotionLogged) {
      logMotionDetected();
      initialMotionLogged = true;
      lastMotionLogTime = currentTime;
    }
    
    // Turn off built-in LED and turn on external LED
    digitalWrite(BUILTIN_LED, LOW);
    builtinLedState = false;
    digitalWrite(EXTERNAL_LED, HIGH);
    
    lastMotionState = true;
  }
  // Log continuous motion (much less frequently)
  else if (pirValue == HIGH && detect && initialMotionLogged && (currentTime - lastMotionLogTime >= motionLogInterval)) {
    logMotionContinuous();
    lastMotionLogTime = currentTime;
  }
  
  // Handle motion end
  if (pirValue == LOW && detect) {
    digitalWrite(EXTERNAL_LED, LOW);
    motionCounter++;
    detect = false;
    initialMotionLogged = false;  // Reset for next motion event
    
    // Log motion ended
    logMotionEnded();
    
    lastMotionState = false;
  }
  
  // Handle built-in LED blinking - only when no motion is detected
  if (!detect && currentTime - lastBlinkTime >= blinkInterval) {
    lastBlinkTime = currentTime;
    builtinLedState = !builtinLedState;
    digitalWrite(BUILTIN_LED, builtinLedState ? HIGH : LOW);
  }
  
  // Log no-motion status periodically (less frequently)
  if (!detect && (currentTime - lastNoMotionLogTime >= noMotionLogInterval)) {
    logNoMotionStatus();
    lastNoMotionLogTime = currentTime;
  }
  
  // Print detailed system status every 30 seconds
  static unsigned long lastStatusPrint = 0;
  if (currentTime - lastStatusPrint >= 30000) {
    lastStatusPrint = currentTime;
    logSystemStatus();
  }
  
  // Increased delay to reduce system load and logging frequency
  delay(500);
}