#include <Arduino.h>
#include "config.h"
// #include "7Seg.h"
#include "process_counter.h"
#include "WifiPostal.h"
#include "ESPAsyncWebServer.h"
#include <AsyncTCP.h>
#include "webserver.h"


AsyncWebServer server(80);
DNSServer dnsServer; 
void SysLog() {
  static unsigned long lastLog = 0;
  if (millis() - lastLog < 10000) return;
  lastLog = millis();
  uint32_t heapSize = ESP.getHeapSize();
  uint32_t freeHeap = ESP.getFreeHeap();
  uint32_t usedHeap = heapSize - freeHeap;
  uint32_t minFree = ESP.getMinFreeHeap();
  uint32_t largestBlock = ESP.getMaxAllocHeap();
  float fragmentation = 100.0 - ((float)largestBlock / freeHeap * 100);
  
  Serial.printf("[SYS] Free:%dKB Used:%dKB MinFree:%dKB Frag:%.1f%% LargestBlock:%dKB\n",freeHeap/1024, usedHeap/1024,minFree/1024, fragmentation, largestBlock/1024);

  Serial.printf("HTML size: %d bytes\n", strlen_P(index_html));
}

///////////////////////////////////// SETUP \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\/
void setup() {
  Serial.begin(115200);
  delay(1000);
  
  // Print chip info
  Serial.println("\n=================================");
  Serial.printf("Chip: %s Rev %d\n", ESP.getChipModel(), ESP.getChipRevision());
  Serial.printf("Cores: %d\n", ESP.getChipCores());
  Serial.printf("CPU Freq: %d MHz\n", ESP.getCpuFreqMHz());
  Serial.printf("Flash: %d KB\n", ESP.getFlashChipSize() / 1024);
  Serial.printf("PSRAM: %d KB\n", ESP.getPsramSize() / 1024);
  Serial.println("=================================\n");
  
//   // Configure input pins
//   pinMode(inputCount1, INPUT_PULLUP);
//   pinMode(inputCount2, INPUT_PULLUP);
// //   pinMode(inputReset, INPUT_PULLUP);
//     pinMode(inputCount3, INPUT_PULLUP);
  
  // Option: Use interrupts instead of polling
  // attachInterrupt(digitalPinToInterrupt(inputCount1), count1_ISR, FALLING);
  // attachInterrupt(digitalPinToInterrupt(inputCount2), count2_ISR, FALLING);
  
  // Initialize hardware
  // PinMapInit();
  // bool hasData = initEEPROM();
  // if (hasData) {
  //   loadFromEEPROM(); 
  // }

  
  // // Configure 7-segment pins
  // segPin.segData1 = DATA1;
  // segPin.segData2 = DATA2;
  // segPin.segData3 = DATA3;
  // segPin.segSHCP  = SHCP;
  // segPin.segSTCP  = STCP;
  
  // // Test display with 000
  // PrintSeg(Seg[0], Seg[0], Seg1[0]);
  // latch();
  // Initialize Process Counter
  SetupProcessCounter();
  Serial.println("[Setup] Process Counter initialized");
  
  // Initialize WiFi Access Point
  WiFi_AP_setup(server);
  Serial.println("[Setup] WiFi AP started");


  webserverSetup(server);
  Serial.println("[Setup] WiFi Management initialized");
  
  // Auto-reconnect WiFi if saved
  if (strlen(settings.ssid) > 0) {
    Serial.printf("[WiFi] Auto-connecting to '%s'...\n", settings.ssid);
    switchToDualMode();
    
    // Configure static IP if provided
    if (strlen(settings.staticIP) > 0 && strcmp(settings.staticIP, " ") != 0) {
      IPAddress ip, gw, sn;
      ip.fromString(settings.staticIP);
      gw.fromString(settings.gateway);
      sn.fromString(settings.subnet);
      WiFi.config(ip, gw, sn);
      Serial.println("[WiFi] Using static IP");
    }
    
    WiFi.begin(settings.ssid, settings.password);
  }
  
  // Start DNS Server (for captive portal)
  // dnsServer.start(53, "*", WiFi.softAPIP());
  Serial.printf("[Setup] DNS Server started at %s\n", WiFi.softAPIP().toString().c_str());
  
  // Start AsyncWebServer
  server.begin();
  Serial.println("[Setup] Web Server started");
  
  Serial.println("\n=================================");
  Serial.println("Setup complete!");
  Serial.printf("Connect to WiFi: %s\n", APssid);
  Serial.printf("Open browser: http://4.3.2.1\n");
  Serial.println("=================================\n");
}

///////////////////////////////////// LOOP \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\/
void loop() {
  WiFi_AP_loop();
  SysLog();
  // processSerialCommand();
  // processAutoIncrement();  // Auto increment plan if enabled
  // processCounter();        // Check counter states
  // updateDisplay();         // Update LED 7-segment display
  // saveToEEPROM();         // Save settings periodically
  LoopProcessCounter();
  webserverLoop();

}