#include <Arduino.h>  //not needed in the arduino ide
#include <WiFi.h>

#include <ESPAsyncWebServer.h>	
#include <ArduinoJson.h>
#include "process_counter.h"
#include <esp_wifi.h>	
// ============================================
// WiFi Mode State Machine
// ============================================
enum WiFiModeState {
  MODE_AP_ONLY,        // Chỉ AP
  MODE_DUAL_WAITING,   // AP + STA, chờ user vào STA
  MODE_STA_ONLY        // Chỉ STA, AP tắt
};

// ============================================
// Global State Variables
// ============================================
namespace WebServerState {
  static WiFiModeState currentMode = MODE_AP_ONLY;
  static unsigned long staConnectedTime = 0;
  static unsigned long lastSTAClientTime = 0;
  static bool hasSTAClient = false;
  
  // Timeouts
  static const unsigned long STA_WAIT_TIMEOUT = 3 * 60 * 1000;   // 3 phút chờ user vào STA
  static const unsigned long STA_IDLE_TIMEOUT = 5 * 60 * 1000;   // 5 phút không có client → Bật AP
  static const unsigned long CHECK_INTERVAL = 5000;               // Check mỗi 5s
  static unsigned long lastCheckTime = 0;
}

// ============================================
// Helper Functions (inline)
// ============================================

// Kiểm tra IP có phải từ STA subnet không
inline bool isFromSTASubnet(const IPAddress &clientIP) {
  if (WiFi.status() != WL_CONNECTED) return false;
  
  IPAddress staIP = WiFi.localIP();
  IPAddress subnet = WiFi.subnetMask();
  
  // So sánh subnet (192.168.0.x)
  for (int i = 0; i < 3; i++) {
    if ((clientIP[i] & subnet[i]) != (staIP[i] & subnet[i])) {
      return false;
    }
  }
  
  return true;
}

// Switch to AP mode only
inline void switchToAPMode() {
  if (WebServerState::currentMode == MODE_AP_ONLY) return;
  
  Serial.println("[WiFi] → AP ONLY mode");
  WiFi.disconnect();
  WiFi.mode(WIFI_AP);
  WebServerState::currentMode = MODE_AP_ONLY;
  WebServerState::hasSTAClient = false;
  
  Serial.printf("[WiFi] AP: %s\n", WiFi.softAPIP().toString().c_str());
}

// Switch to DUAL mode (AP + STA)
inline void switchToDualMode() {
  if (WebServerState::currentMode == MODE_DUAL_WAITING) return;
  
  Serial.println("[WiFi] → DUAL mode (AP + STA)");
  WiFi.mode(WIFI_AP_STA);
  WebServerState::currentMode = MODE_DUAL_WAITING;
  WebServerState::staConnectedTime = millis();
  WebServerState::hasSTAClient = false;
  
  Serial.println("[WiFi] Waiting for user to access STA IP...");
}

// Switch to STA ONLY (tắt AP)
inline void switchToSTAOnly() {
  if (WebServerState::currentMode == MODE_STA_ONLY) return;
  
  Serial.println("[WiFi] → STA ONLY mode (AP OFF)");
  WiFi.mode(WIFI_STA);
  WebServerState::currentMode = MODE_STA_ONLY;
  WebServerState::lastSTAClientTime = millis();
  
  Serial.printf("[WiFi] STA: %s\n", WiFi.localIP().toString().c_str());
}

// Track client access
inline void trackClientAccess(const IPAddress &clientIP) {
  if (isFromSTASubnet(clientIP)) {
    WebServerState::hasSTAClient = true;
    WebServerState::lastSTAClientTime = millis();
    
    // Nếu đang DUAL và có client STA → Tắt AP
    if (WebServerState::currentMode == MODE_DUAL_WAITING) {
      Serial.printf("[Client] STA client detected: %s\n", clientIP.toString().c_str());
      switchToSTAOnly();
    }
  }
}

// WiFi Event Handler
inline void onWiFiEvent(WiFiEvent_t event) {
  switch(event) {
    case ARDUINO_EVENT_WIFI_STA_START:
      Serial.println("[WiFi Event] STA Started");
      break;
      
    case ARDUINO_EVENT_WIFI_STA_CONNECTED:
      Serial.println("[WiFi Event] ✅ Connected to AP");
      break;
      
    case ARDUINO_EVENT_WIFI_STA_GOT_IP:
      Serial.print("[WiFi Event] ✅ Got IP: ");
      Serial.println(WiFi.localIP());
      WebServerState::staConnectedTime = millis();
      break;
      
    case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
      Serial.println("[WiFi Event] ❌ Disconnected");
      // Auto switch về AP trong webserverLoop()
      break;
      
    default:
      break;
  }
}

// ============================================
// Setup Function
// ============================================
inline void webserverSetup(AsyncWebServer &server) {
  Serial.println("[WebServer] Setting up WiFi management APIs...");
  
  // WiFi Event Handler
  WiFi.onEvent(onWiFiEvent);
    server.on("/api/status", HTTP_GET, [](AsyncWebServerRequest *request) {
    StaticJsonDocument<512> doc;
    
    doc["plan"] = settings.plan;
    doc["planMax"]       = settings.planMax;
    doc["planDelay"] = settings.planDelay;
    doc["planRunning"] = settings.planRunning;
    doc["planMultiple"] = settings.planMultiple;
    doc["result"] = settings.result;
    doc["counterMultiple"] = settings.counterMultiple;
    doc["displayEnabled"] = settings.displayEnabled;
    
    String output;
    serializeJson(doc, output);
    
    Serial.println("[API] /api/status response: " + output);
    request->send(200, "application/json", output);
  });
  
  
  // ========== API: Device Config - GET ==========
  server.on("/api/device-config", HTTP_GET, [](AsyncWebServerRequest *request) {
      // Track client
      trackClientAccess(request->client()->remoteIP());
      
      StaticJsonDocument<512> doc;
      doc["lineName"] = WifigConfig.lineName;
      doc["Device"] = WifigConfig.Device;
      doc["debounceTime"] = settings.debounceTime;
      doc["ssid"] = settings.ssid;
      doc["password"] = settings.password;
      doc["staticIP"] = settings.staticIP;
      doc["gateway"] = settings.gateway;
      doc["subnet"] = settings.subnet;
      
      String output;
      serializeJson(doc, output);
      request->send(200, "application/json", output);
  });

  // ========== API: Device Config - POST ==========
  server.on("/api/device-config", HTTP_POST, [](AsyncWebServerRequest *request) {
      // Track client
      trackClientAccess(request->client()->remoteIP());
      
      bool needSave = false;
      
      if (request->hasParam("lineName", true)) {
          String newLineName = request->getParam("lineName", true)->value();
          if (newLineName.length() > 0 && newLineName.length() <= 31) {
              strncpy(WifigConfig.lineName, newLineName.c_str(), 31);
              WifigConfig.lineName[31] = '\0';
              needSave = true;
          }
      }
      
      if (request->hasParam("Device", true)) {
          uint8_t newDevice = request->getParam("Device", true)->value().toInt();
          if (newDevice >= 1 && newDevice <= 255) {
              WifigConfig.Device = newDevice;
              needSave = true;
          }
      }
      
      if (request->hasParam("debounceTime", true)) {
          settings.debounceTime = request->getParam("debounceTime", true)->value().toInt();
          needSave = true;
      }
      
      if (request->hasParam("ssid", true)) {
          String ssid = request->getParam("ssid", true)->value();
          strncpy(settings.ssid, ssid.c_str(), 31);
          settings.ssid[31] = '\0';
          needSave = true;
      }
      
      if (request->hasParam("wifiPassword", true)) {
          String password = request->getParam("wifiPassword", true)->value();
          strncpy(settings.password, password.c_str(), 31);
          settings.password[31] = '\0';
          needSave = true;
      }
      
      if (request->hasParam("staticIP", true)) {
          String staticIP = request->getParam("staticIP", true)->value();
          strncpy(settings.staticIP, staticIP.c_str(), 15);
          settings.staticIP[15] = '\0';
          needSave = true;
      }
      
      if (request->hasParam("gateway", true)) {
          String gateway = request->getParam("gateway", true)->value();
          strncpy(settings.gateway, gateway.c_str(), 15);
          settings.gateway[15] = '\0';
          needSave = true;
      }
      
      if (request->hasParam("subnet", true)) {
          String subnet = request->getParam("subnet", true)->value();
          strncpy(settings.subnet, subnet.c_str(), 15);
          settings.subnet[15] = '\0';
          needSave = true;
      }
      
      if (needSave) {
          saveProjectConfig(WifigConfig);
          saveToEEPROM();
          Serial.printf("[API] ✅ Config saved: %s / Device %d / WiFi: %s\n", 
                      WifigConfig.lineName, WifigConfig.Device, settings.ssid);
          request->send(200, "text/plain", "OK");
      } else {
          request->send(400, "text/plain", "No valid parameters");
      }
  });

  // ========== API: WiFi Switching - POST ==========
  server.on("/api/wifi-switching", HTTP_POST, [](AsyncWebServerRequest *request) {
      // Track client
      trackClientAccess(request->client()->remoteIP());
      
      if (strlen(settings.ssid) == 0) {
          StaticJsonDocument<128> doc;
          doc["success"] = false;
          doc["message"] = "No WiFi SSID configured";
          
          String output;
          serializeJson(doc, output);
          request->send(400, "application/json", output);
          return;
      }
      
      // Switch to DUAL mode
      switchToDualMode();
      
      // Configure static IP if provided
      if (strlen(settings.staticIP) > 0 && strcmp(settings.staticIP, " ") != 0) {
          IPAddress ip, gw, sn;
          if (ip.fromString(settings.staticIP) && 
              gw.fromString(settings.gateway) && 
              sn.fromString(settings.subnet)) {
              WiFi.config(ip, gw, sn);
              Serial.println("[WiFi] Using static IP");
          }
      }
      
      WiFi.begin(settings.ssid, settings.password);
      
      StaticJsonDocument<128> doc;
      doc["success"] = true;
      doc["message"] = "Connecting to WiFi...";
      
      String output;
      serializeJson(doc, output);
      
      Serial.printf("[WiFi] Connecting to: %s\n", settings.ssid);
      request->send(200, "application/json", output);
  });

  // ========== API: WiFi Status - GET ==========
  server.on("/api/wifi-status", HTTP_GET, [](AsyncWebServerRequest *request) {
      // Track client
      trackClientAccess(request->client()->remoteIP());
      
      StaticJsonDocument<512> doc;
      
      bool staConnected = (WiFi.status() == WL_CONNECTED);
      
      doc["staConnected"] = staConnected;
      doc["apIP"] = WiFi.softAPIP().toString();
      
      // Mode info
      if (WebServerState::currentMode == MODE_AP_ONLY) {
          doc["mode"] = "AP_ONLY";
      } else if (WebServerState::currentMode == MODE_DUAL_WAITING) {
          doc["mode"] = "DUAL";
          unsigned long waitTime = (millis() - WebServerState::staConnectedTime) / 1000;
          doc["waitTime"] = waitTime;
      } else {
          doc["mode"] = "STA_ONLY";
          unsigned long idleTime = (millis() - WebServerState::lastSTAClientTime) / 1000;
          doc["idleTime"] = idleTime;
      }
      
      if (staConnected) {
          doc["staIP"] = WiFi.localIP().toString();
          doc["rssi"] = WiFi.RSSI();
          doc["message"] = "Connected";
      } else {
          doc["staIP"] = "";
          doc["message"] = "Not connected";
      }
      
      String output;
      serializeJson(doc, output);
      request->send(200, "application/json", output);
  });
  
  Serial.println("[WebServer] ✅ WiFi APIs registered");
}

// ============================================
// Loop Function - Auto Mode Management
// ============================================
inline void webserverLoop() {
  // Check mỗi 5 giây
  if (millis() - WebServerState::lastCheckTime < WebServerState::CHECK_INTERVAL) {
    return;
  }
  WebServerState::lastCheckTime = millis();
  
  // ========== CASE 1: AP ONLY ==========
  if (WebServerState::currentMode == MODE_AP_ONLY) {
    // Không làm gì, chờ user config WiFi
    return;
  }
  
  // ========== CASE 2: DUAL MODE - Chờ user vào STA IP ==========
  if (WebServerState::currentMode == MODE_DUAL_WAITING) {
    // Check STA còn connected không
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("[WiFi] STA disconnected → AP mode");
      switchToAPMode();
      return;
    }
    
    // Đã có client từ STA → Đã switch trong trackClientAccess()
    if (WebServerState::hasSTAClient) {
      return;
    }
    
    // Timeout 3 phút không có ai vào → Giữ DUAL (hoặc về AP)
    unsigned long elapsedTime = millis() - WebServerState::staConnectedTime;
    if (elapsedTime > WebServerState::STA_WAIT_TIMEOUT) {
      Serial.println("[WiFi] Timeout 3 min, no STA client → Keep DUAL mode");
      // Option 1: Giữ DUAL để user có thể vào sau
      // Option 2: Về AP mode để tiết kiệm năng lượng
      // switchToAPMode();  // Uncomment nếu muốn về AP
      return;
    }
    
    return;
  }
  
  // ========== CASE 3: STA ONLY - Đã có client ==========
  if (WebServerState::currentMode == MODE_STA_ONLY) {
    // Check STA còn connected không
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("[WiFi] STA disconnected → AP mode");
      switchToAPMode();
      return;
    }
    
    // Có client → Reset timer (đã handle trong trackClientAccess)
    if (WebServerState::hasSTAClient) {
      WebServerState::hasSTAClient = false;  // Reset flag
      return;
    }
    
    // Timeout 5 phút không có client → Bật lại AP
    unsigned long idleTime = millis() - WebServerState::lastSTAClientTime;
    if (idleTime > WebServerState::STA_IDLE_TIMEOUT) {
      Serial.println("[WiFi] No client for 5 min → DUAL mode");
      switchToDualMode();
      return;
    }
    
    return;
  }
}
