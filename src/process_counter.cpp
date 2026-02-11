#include <Arduino.h>
#include "process_counter.h"
#include "7Seg.h"
#include <EEPROM.h>
#include <LittleFS.h>
#include <ArduinoJson.h>
#define CONFIG_FILE "/project_config.json"
#define MAX_DISPLAY_VALUE 9999
#define LED_PLAN_RUNNING 13 
///////////////////////////////////// VARIABLES DEFINITION \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\/
uint8_t SHCP = 0;
uint8_t STCP = 0;
uint8_t DATA1 = 0;
uint8_t DATA2 = 0;
uint8_t DATA3 = 0;
uint8_t Signal_LED = 0;
uint8_t Startus_LED = 0;
uint8_t M0 = 0;
uint8_t M1 = 0;

// Settings settings = {
//   0, 0, 9999, 450, 1000, false, 200, false,
//   1,    // planMultiple = 1
//   1,     // counterMultiple = 1
//   true,
//   {},             // ssid (empty - chưa config)
//   {},             // password (empty)
//   {},             // staticIP (empty - dùng DHCP)
//   "192.168.1.1",  // gateway
//   "255.255.255.0", // subnet
//   {0,0,0}
// };

Settings settings = {
  0,              // plan
  0,              // result
  9999,           // planMax
  450,            // pcsPerHour
  1000,           // planDelay
  false,          // debug
  
  {},             // ssid - rỗng
  {},             // password - rỗng
  {},             // staticIP - rỗng
  {},             // gateway - rỗng
  {},             // subnet - rỗng
  
  200,            // debounceTime
  false,          // planRunning
  1,              // planMultiple
  1,              // counterMultiple
  true,           // displayEnabled
  
  {0, 0, 0}       // counterResult
};
void initDefaultSettings() {
  strcpy(settings.gateway, "192.168.1.1");
  strcpy(settings.subnet, "255.255.255.0");
  // ssid, password, staticIP để rỗng
}

#define NUM_COUNTERS 3

int CountOT_m = 0;
int CountOT_Hm = 0;
int CountOT_Lm = 0;

int inputCount1 = X2;  // pin 34
int inputCount2 = X1;  // pin 35
int inputCount3 = X0;  // pin 32

struct CounterConfig {
  uint8_t  pin;
  bool     enabled;
  uint16_t filter;
  uint8_t  multiple;
};

unsigned long lastPlanTime = 0;
// bool planRunning = false;
unsigned long lastimeDisplay = millis();

///////////////////////////////////// PIN MAPPING INIT \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\/
void PinMapInit() {
  Serial.println(">>> PinMapInit()");
  int ModuleType = 2;
  Serial.println("ModuleType:" + String(ModuleType));

  uint8_t MapPin0[10] = {25, 26, 2, 15, 19, 27, 13, 22, 21, 4};
  for (byte i = 0; i < 10; i++) MapPin[i] = MapPin0[i];

  SHCP = MapPin[0]; STCP = MapPin[1]; DATA1 = MapPin[2]; DATA2 = MapPin[3]; DATA3 = MapPin[4];
  Signal_LED = MapPin[5]; Startus_LED = MapPin[6]; M0 = MapPin[7]; M1 = MapPin[8];

  pinMode(SHCP, OUTPUT); pinMode(STCP, OUTPUT); pinMode(DATA1, OUTPUT); pinMode(DATA2, OUTPUT); pinMode(DATA3, OUTPUT);
  pinMode(M0, OUTPUT); pinMode(M1, OUTPUT); pinMode(Signal_LED, OUTPUT); pinMode(Startus_LED, OUTPUT);
  pinMode(0, INPUT_PULLUP);

  AddData7Seg(1, true); AddData7Seg(0, false);
  Serial.println(" [PIN] PinMapInit done");
}

///////////////////////////////////// OVERTIME CALCULATION \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\/
void calculateOT() {
  float nums = 0;
  if (settings.plan > settings.result && settings.pcsPerHour > 0) {
    CountOT_m = (settings.plan - settings.result) * 100;
    nums = CountOT_m / settings.pcsPerHour;
    CountOT_Hm = nums / 100;
    CountOT_Lm = nums - (CountOT_Hm * 100);
  } else {
    CountOT_m = CountOT_Hm = CountOT_Lm = 0;
  }
}

///////////////////////////////////// EEPROM FUNCTIONS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\/
bool initEEPROM() {
    const int EEPROM_SIZE = 14;  // 14 bytes
    
    EEPROM.begin(EEPROM_SIZE);
    
    uint16_t testPlan = EEPROM.readUShort(0);
    
    if (testPlan == 0xFFFF || testPlan > 9999) {
        Serial.println("[EEPROM] Invalid data, initializing defaults...");
        
        settings.plan = 0;
        settings.result = 0;
        settings.planRunning = false;
        settings.planMultiple = 1;
        settings.counterMultiple = 1;
        settings.displayEnabled = true;
        
        for (int i = 0; i < NUM_COUNTERS; i++) {
            settings.counterResult[i] = 0;
        }
        
        saveToEEPROM();
    }
    
    Serial.println("[EEPROM] Initialized (14 bytes)");
    return true;
}
///////////////////////////////////// BUTTON PROCESSING \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\/
void processCounter() {
  // CounterConfig counters[NUM_COUNTERS] = {
    // { (uint8_t)inputCount1, settings.counterEnabled[0], settings.counterFilter[0], settings.counterMultiple[0] },
    // { (uint8_t)inputCount2, settings.counterEnabled[1], settings.counterFilter[1], settings.counterMultiple[1] },
    // { (uint8_t)inputCount3, settings.counterEnabled[2], settings.counterFilter[2], settings.counterMultiple[2] }
    // const uint8_t pins[NUM_COUNTERS] = {(uint8_t)inputCount1, (uint8_t)inputCount2, (uint8_t)inputCount3};
  // };
  static unsigned long lastDebounceTime[NUM_COUNTERS] = {0, 0, 0};
  static uint8_t lastReading[NUM_COUNTERS] = {HIGH, HIGH, HIGH};
  // static unsigned long lastTrigger[NUM_COUNTERS] = {0, 0, 0};
  static bool stableState[NUM_COUNTERS] = {HIGH, HIGH, HIGH};
  

  unsigned long currentTime = millis();

  bool reading[NUM_COUNTERS];
  reading[0] = digitalRead(inputCount1);
  reading[1] = digitalRead(inputCount2);
  reading[2] = digitalRead(inputCount3);
  bool needUpdate = false; 

  for (int i = 0; i < NUM_COUNTERS; i++) {
    // if (!counters[i].enabled) {
    //   lastState[i] = digitalRead(counters[i].pin);
    //   continue;
    // }
    // uint8_t state = digitalRead(pins[i]);
    // if(lastState)

    // uint8_t state = digitalRead(counters[i].pin);

    // if (lastState[i] == HIGH && state == LOW) {
    //   unsigned long now = millis();
      // if (now - lastTrigger[i] >= counters[i].filter) {
      //   lastTrigger[i] = now;
      //   // cộng riêng cho từng counter
      //   settings.counterResult[i] += counters[i].multiple;
      //   // tổng cộng vào result chung
      //   settings.result += counters[i].multiple;
      //   if (settings.result > settings.planMax) settings.result = settings.planMax;
      //   Serial.printf("[Counter%d] +%d → Result: %d\n", i+1, counters[i].multiple, settings.result);

      //   saveProjectConfig(WifigConfig);
      //   Serial.println("[JSON] Counter result saved immediately");
      // }
      // uint8_t state = digitalRead(pins[i]);
    //   if(lastState[i] == HIGH && state == LOW) {
    //     unsigned long now = millis();
    //   if (now - lastTrigger[i] >= settings.debounceTime) {
    //     lastTrigger[i] = now;
    //     // cộng riêng cho từng counter
    //     // settings.counterResult[i] += 1; 
    //     // tổng cộng vào result chung
    //     // settings.result += 1;

    //     if (settings.result >= 9999) { // nếu mà đếm tới 9999 thì nó ngừng lại 
    //       // Serial.printf("[Counter%d] Already at MAX (9999) - STOPPED\n", i+1);
    //       lastState[i] = state;
    //       continue;  // Bỏ qua, không đếm nữa
    //     }
    //     settings.counterResult[i] += settings.counterMultiple;
    //     settings.result += settings.counterMultiple;
    //     if (settings.result > settings.planMax) settings.result = settings.planMax;
    //     Serial.printf("[Counter%d] +%d → Result: %d\n", i+1, settings.counterMultiple, settings.result);

    //     saveProjectConfig(WifigConfig);
    //     Serial.println("[JSON] Counter result saved immediately");
    //     updateBySocket();
    //   }
    // }
        // for (int i = 0; i < NUM_COUNTERS; i++) {
        // Nếu trạng thái thay đổi → reset debounce timer
    // Nếu trạng thái thay đổi → reset debounce timer
    if (reading[i] != lastReading[i]) {
        lastDebounceTime[i] = currentTime;
        lastReading[i] = reading[i];
    }
    
    // Kiểm tra đã stable chưa
    if ((currentTime - lastDebounceTime[i]) > settings.debounceTime) {
        // Phát hiện cạnh xuống (HIGH → LOW)
        if (stableState[i] == HIGH && reading[i] == LOW) {
            stableState[i] = LOW;
            
            // Tính tổng nhanh
          int total = settings.counterResult[0] + settings.counterResult[1] + settings.counterResult[2];
          int wouldBe = total + settings.counterMultiple;

          if (wouldBe <= MAX_DISPLAY_VALUE) {
              settings.counterResult[i] += settings.counterMultiple;
              settings.result = wouldBe;
              needUpdate = true;
          } else {
              settings.result = MAX_DISPLAY_VALUE;
              needUpdate = true;
          }
        }
        // Cập nhật stable state cho cạnh lên (LOW → HIGH)
        else if (stableState[i] == LOW && reading[i] == HIGH) {
            stableState[i] = HIGH;
        }
    }
  }
  
    // lastState[i] = state;
    if (needUpdate) {
        // Tính lại result nếu chưa bị clamp
        if (settings.result != settings.planMax) {
            int totalFromCounters = settings.counterResult[0] + 
                                   settings.counterResult[1] + 
                                   settings.counterResult[2];
            settings.result = totalFromCounters;
            
            if (settings.result > settings.planMax) {
                settings.result = settings.planMax;
            }
        }
        
        saveToEEPROM();   
    }
}
void saveToEEPROM() {
    // Static cache để tránh ghi trùng
    static uint16_t lastPlan = 0xFFFF;
    static uint16_t lastResult = 0xFFFF;
    static uint8_t lastPlanRunning = 0xFF;
    static uint8_t lastPlanMultiple = 0xFF;
    static uint8_t lastCounterMultiple = 0xFF;
    static uint8_t lastDisplayEnabled = 0xFF;
    static uint16_t lastCounterResult[NUM_COUNTERS] = {0xFFFF, 0xFFFF, 0xFFFF};
    static uint16_t lastDebounceTime = 0xFFFF;
    
    // Tính tổng result 
    // settings.result = settings.counterResult[0] + settings.counterResult[1] + settings.counterResult[2];
    
    // Kiểm tra có thay đổi không
    bool changed = false;
    changed |= (settings.plan != lastPlan);
    changed |= (settings.result != lastResult);
    changed |= (settings.planRunning != lastPlanRunning);
    changed |= (settings.planMultiple != lastPlanMultiple);
    changed |= (settings.counterMultiple != lastCounterMultiple);
    changed |= (settings.displayEnabled != lastDisplayEnabled);
    changed |= (settings.debounceTime != lastDebounceTime);
    
    for (int i = 0; i < NUM_COUNTERS; i++) {
        changed |= (settings.counterResult[i] != lastCounterResult[i]);
    }
    
    if (!changed) return;
    int addr = 0;
    EEPROM.writeUShort(addr, (uint16_t)settings.plan);              addr += 2; // 0-1
    EEPROM.writeUShort(addr, (uint16_t)settings.result);            addr += 2; // 2-3
    EEPROM.writeByte(addr, (uint8_t)settings.planRunning);          addr += 1; // 4
    EEPROM.writeByte(addr, settings.planMultiple);                  addr += 1; // 5
    EEPROM.writeByte(addr, settings.counterMultiple);               addr += 1; // 6
    EEPROM.writeUShort(addr, (uint16_t)settings.counterResult[0]);  addr += 2; // 7-8
    EEPROM.writeUShort(addr, (uint16_t)settings.counterResult[1]);  addr += 2; // 9-10
    EEPROM.writeUShort(addr, (uint16_t)settings.counterResult[2]);  addr += 2; // 11-12
    EEPROM.writeByte(addr, (uint8_t)settings.displayEnabled);       addr += 1;
    EEPROM.writeUShort(addr, settings.debounceTime);                addr += 2;
    
    EEPROM.commit();
    int ledState = settings.planRunning ? HIGH : LOW;
    digitalWrite(LED_PLAN_RUNNING, ledState);
    
    Serial.printf("[LED] Pin %d set to %s (planRunning=%s)\n",
                  LED_PLAN_RUNNING,
                  ledState == HIGH ? "HIGH" : "LOW",
                  settings.planRunning ? "true" : "false");
    // Update cache
    lastPlan = settings.plan;
    lastResult = settings.result;
    lastPlanRunning = settings.planRunning;
    lastPlanMultiple = settings.planMultiple;
    lastCounterMultiple = settings.counterMultiple;
    lastDisplayEnabled = settings.displayEnabled; 
    lastDebounceTime = settings.debounceTime;
    for (int i = 0; i < NUM_COUNTERS; i++) {
        lastCounterResult[i] = settings.counterResult[i];
    }
    
    Serial.printf("[EEPROM] Saved: Plan=%d, Result=%d, Running=%s, Display=%s, Debounce=%dms, Counters=[%d,%d,%d]\n",
                      settings.plan, settings.result, 
                      settings.planRunning ? "true" : "false",
                      settings.displayEnabled ? "ON" : "OFF",
                      settings.debounceTime,
                      settings.counterResult[0], settings.counterResult[1], settings.counterResult[2]);
    
    updateBySocket();
}

void loadFromEEPROM() {
    int addr = 0;

    settings.plan = EEPROM.readUShort(addr);              addr += 2; // 0-1
    settings.result = EEPROM.readUShort(addr);            addr += 2; // 2-3
    settings.planRunning = EEPROM.readByte(addr);         addr += 1; // 4
    settings.planMultiple = EEPROM.readByte(addr);        addr += 1; // 5
    settings.counterMultiple = EEPROM.readByte(addr);     addr += 1; // 6
    settings.counterResult[0] = EEPROM.readUShort(addr);  addr += 2; // 7-8
    settings.counterResult[1] = EEPROM.readUShort(addr);  addr += 2; // 9-10
    settings.counterResult[2] = EEPROM.readUShort(addr);  addr += 2; // 11-12
    settings.displayEnabled = EEPROM.readByte(addr);      addr += 1;  // 13
    settings.debounceTime = EEPROM.readUShort(addr);      addr += 2;
    
    if (settings.plan > 9999) settings.plan = 0;
    if (settings.result > 9999) settings.result = 0;
    if (settings.planRunning > 1) settings.planRunning = false;
    if (settings.planMultiple == 0 || settings.planMultiple > 255) settings.planMultiple = 1;
    if (settings.counterMultiple == 0 || settings.counterMultiple > 255) settings.counterMultiple = 1;
    if (settings.displayEnabled > 1) settings.displayEnabled = true;
        if (settings.debounceTime < 10 || settings.debounceTime > 1000) {
        settings.debounceTime = 50;  // Default 50ms
    }
    
    for (int i = 0; i < NUM_COUNTERS; i++) {
        if (settings.counterResult[i] > 9999) settings.counterResult[i] = 0;
    }
    if (settings.displayEnabled != 0 && settings.displayEnabled != 1) {
      settings.displayEnabled = true;  // Default ON nếu giá trị rác (0xFF, 0x02...)
    }
    for (int i = 0; i < NUM_COUNTERS; i++) {
      if (settings.counterResult[i] > 9999 || settings.counterResult[i] < 0) {
          settings.counterResult[i] = 0;  // Reset nếu giá trị rác
      }
    }
    digitalWrite(LED_PLAN_RUNNING, settings.planRunning ? HIGH : LOW);
    Serial.printf("[EEPROM] Loaded: Plan=%d, Result=%d, Running=%s, Display=%s, Debounce=%dms, Counters=[%d,%d,%d]\n",
                  settings.plan, settings.result,
                  settings.planRunning ? "true" : "false",
                  settings.displayEnabled ? "ON" : "OFF",
                  settings.debounceTime, 
                  settings.counterResult[0], settings.counterResult[1], settings.counterResult[2]);
}
///////////////////////////////////// ISR HANDLERS (FOR INTERRUPT MODE) \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\/
// void IRAM_ATTR count1_ISR() {
//   unsigned long now = millis();
//   if (now - lastCount1 > settings.debounceDelay) {
//     settings.result++;
//     lastCount1 = now;
//   }
// }

// void IRAM_ATTR count2_ISR() {
//   unsigned long now = millis();
//   if (now - lastCount2 > settings.debounceDelay) {
//     settings.result++;
//     lastCount2 = now;
//   }
// }

///////////////////////////////////// DISPLAY UPDATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\/
void updateDisplay() {
  unsigned long now = millis();
  
  if (now - lastimeDisplay >= 200) {
    lastimeDisplay = now;
    calculateOT();
    
    if (settings.displayEnabled) {
      // Display bật → hiển thị số bình thường
      displays(settings.plan, settings.result, CountOT_Hm, CountOT_Lm, 
               DATA1, DATA2, DATA3, SHCP, STCP, 0, 0, 0);
    } else {
      // Display tắt → gửi 0 cho tất cả LED
      OffAll();
      latch();
    }
  }
}

///////////////////////////////////// AUTO INCREMENT PLAN \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\/


void processAutoIncrement() {
  unsigned long now = millis();

  // Kiểm tra planRunning ngay đầu để tránh lần ++ cuối khi vừa STOP
  if (!settings.planRunning || (now - lastPlanTime < settings.planDelay)) {
      return;
  }

  lastPlanTime = now;
  // settings.plan++;
  // if (settings.plan >= 9999) {
  //   settings.plan = 9999;
  //   settings.planRunning = false;
  //   Serial.println("[Auto] Plan reached 9999 - STOPPED");
  // }
  unsigned long nextPlan = (unsigned long)settings.plan + settings.planMultiple;
    if (nextPlan > settings.planMax) {
        settings.plan = settings.planMax;
        settings.planRunning = false;
        Serial.println("[Auto] Plan reached planMax - STOPPED");
      } else {
      settings.plan = nextPlan;
    }

  Serial.printf("[Auto] Plan: %d / %d (delay: %lums)\n", 
                  settings.plan, settings.planMax, settings.planDelay);
  // updateBySocket();
}
void processSerialCommand() {
  if (Serial.available() > 0) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    
    // Tách lệnh và tham số
    int spaceIndex = cmd.indexOf(' ');
    String command = "";
    String param = "";
    
    if (spaceIndex > 0) {
      command = cmd.substring(0, spaceIndex);
      param = cmd.substring(spaceIndex + 1);
      command.toUpperCase();
      param.trim();
    } else {
      command = cmd;
      command.toUpperCase();
    }
    
    // Xử lý lệnh START
    if (command == "START") {
      settings.planRunning = true;
      lastPlanTime = millis();
      if (param == "0" || param == "reset") {
        settings.plan = 0;
        Serial.println("[CMD] Plan RESTARTED from 0");
      } else {
        if (param.length() > 0) {
          int speed = param.toInt();
          if (speed > 0 && speed <= 10000) settings.planDelay = speed;
        }
        Serial.printf("[CMD] Plan STARTED from current value (Plan=%d)\n", settings.plan);
      }
      saveToEEPROM();
    }
    
    // Xử lý lệnh STOP
    else if (command == "STOP") {
      settings.planRunning = false;
      Serial.println("[CMD] Plan auto-increment STOPPED");
      saveToEEPROM();
    }
    
    // Xử lý lệnh RESET
    else if (command == "RESET") {
      settings.plan = 0;
      settings.result = 0;
      
      for(int i = 0; i < NUM_COUNTERS; i++) {
        settings.counterResult[i] = 0;
      }
      
      settings.planRunning = false;
      saveToEEPROM();
      saveProjectConfig(WifigConfig);
      updateDisplay();
      Serial.println("[CMD] Plan & Counters RESET");
    }
    
    else if (command == "FORMAT" || command == "CLEAR") {
      Serial.println("[CMD]FORMATTING EEPROM...");
      
      // Xóa toàn bộ EEPROM
      for (int i = 0; i < 512; i++) {
        EEPROM.writeByte(i, 0xFF);
      }
      EEPROM.commit();
      
      Serial.println("[CMD] EEPROM formatted");
      Serial.println("[CMD]Restarting ESP32 in 2 seconds...");
      
      delay(2000);
      ESP.restart();
    }
    
    // Xử lý lệnh STATUS
    else if (command == "STATUS") {
      Serial.printf("[STATUS] Plan: %d | Result: %d | Running: %s | Display: %s | Speed: %lums\n", 
                    settings.plan, settings.result, 
                    settings.planRunning ? "YES" : "NO",
                    settings.displayEnabled ? "ON" : "OFF",  
                    settings.planDelay);
    }
    
    // Xử lý lệnh SPEED
    else if (command == "SPEED") {
      if (param.length() > 0) {
        int speed = param.toInt();
        if (speed > 0 && speed <= 10000) {
          settings.planDelay = speed;
          Serial.printf("[CMD] Speed changed to %dms\n", speed);
          saveProjectConfig(WifigConfig);  
        } else {
          Serial.println("[ERROR] Speed must be 1-10000ms");
        }
      } else {
        Serial.println("[ERROR] Usage: SPEED <milliseconds>");
      }
    }
    
    // Preset tốc độ
    else if (command == "SLOW") {
      settings.planDelay = 2000;
      Serial.println("[CMD] Speed: SLOW (2000ms)");
      saveProjectConfig(WifigConfig);  
    }
    else if (command == "NORMAL") {
      settings.planDelay = 1000;
      Serial.println("[CMD] Speed: NORMAL (1000ms)");
      saveProjectConfig(WifigConfig);  
    }
    else if (command == "FAST") {
      settings.planDelay = 500;
      Serial.println("[CMD] Speed: FAST (500ms)");
      saveProjectConfig(WifigConfig);  
    }
    
    else if (command == "DISPLAY") {
      if (param == "ON" || param == "1") {
        settings.displayEnabled = true;
        Serial.println("[CMD] Display: ON");
      } else if (param == "OFF" || param == "0") {
        settings.displayEnabled = false;
        Serial.println("[CMD] Display: OFF");
      } else {
        settings.displayEnabled = !settings.displayEnabled;
        Serial.printf("[CMD] Display toggled: %s\n", settings.displayEnabled ? "ON" : "OFF");
      }
      saveToEEPROM();
    }
    
    // Lệnh không hợp lệ
    else {
      Serial.println("[ERROR] Unknown command. Available:");
      Serial.println("  START [speed_ms]  - Start counting (optional speed)");
      Serial.println("  STOP              - Stop counting");
      Serial.println("  RESET             - Reset Plan & Result to 0");
      Serial.println("  FORMAT/CLEAR      - Erase EEPROM and restart");  
      Serial.println("  STATUS            - Show current status");
      Serial.println("  SPEED <ms>        - Change speed (1-10000ms)");
      Serial.println("  SLOW/NORMAL/FAST  - Preset speeds");
      Serial.println("  DISPLAY [ON/OFF]  - Toggle display");  
    }
  }
}

bool loadProjectConfig(WifiConfig &cfg) {
  File file = LittleFS.open(CONFIG_FILE, "r");
  if (!file) {
    Serial.println("[Config] File not found, using defaults");
    return false;
  }

  StaticJsonDocument<2048> doc;  // Reduced size (was 1024)
  DeserializationError err = deserializeJson(doc, file);
  file.close();
  
  if (err) {
    Serial.printf("[Config] JSON parse error: %s\n", err.c_str());
    return false;
  }

  // Load WiFi Config
  String lineName = doc["lineName"] | "";
  strncpy(cfg.lineName, lineName.c_str(), sizeof(cfg.lineName) - 1);
  cfg.lineName[sizeof(cfg.lineName) - 1] = '\0';
  
  cfg.Device = doc["Device"] | 0;
  // Load password
  String pwd = doc["password"] | "1";
  strncpy(cfg.password, pwd.c_str(), sizeof(cfg.password) - 1);
  cfg.password[sizeof(cfg.password) - 1] = '\0';

  // Load Counter Settings (from process_counter)
  // settings.plan = doc["plan"] | 0;
  // settings.result = doc["result"] | 0;
  // settings.planSet = doc["planSet"] | 1;
  // settings.resultSet = doc["resultSet"] | 0;
  settings.planMax = doc["planMax"] | 9999;
  settings.pcsPerHour = doc["pcsPerHour"] | 450;
  settings.planDelay = doc["planDelay"] | 1000;
  // settings.planRunning = doc["planRunning"] | false;
  // settings.debounceDelay = doc["debounceDelay"] | 200;
  // settings.debug = doc["debug"] | false;
  // settings.counter1Enabled = doc["counter1Enabled"] | false;
  // settings.counter2Enabled = doc["counter2Enabled"] | false;
  // settings.counter3Enabled = doc["counter3Enabled"] | false;
  // settings.debounceTime = doc["debounceTime"] | 200;
  settings.debounceTime = doc["debounceTime"] | 200; 
  // settings.planMultiple = doc["planMultiple"] | 1;
  // settings.counterMultiple = doc["counterMultiple"] | 1;

  // ========== WiFi Settings STA ==========
  String wifiSsid = doc["wifiSsid"] | "";
  strncpy(settings.ssid, wifiSsid.c_str(), sizeof(settings.ssid) - 1);
  settings.ssid[sizeof(settings.ssid) - 1] = '\0';
  
  String wifiPassword = doc["wifiPassword"] | "";
  strncpy(settings.password, wifiPassword.c_str(), sizeof(settings.password) - 1);
  settings.password[sizeof(settings.password) - 1] = '\0';
  
  String staticIP = doc["staticIP"] | "";
  strncpy(settings.staticIP, staticIP.c_str(), sizeof(settings.staticIP) - 1);
  settings.staticIP[sizeof(settings.staticIP) - 1] = '\0';
  
  String gateway = doc["gateway"] | "192.168.0.1";
  strncpy(settings.gateway, gateway.c_str(), sizeof(settings.gateway) - 1);
  settings.gateway[sizeof(settings.gateway) - 1] = '\0';
  
  String subnet = doc["subnet"] | "255.255.255.0";
  strncpy(settings.subnet, subnet.c_str(), sizeof(settings.subnet) - 1);
  settings.subnet[sizeof(settings.subnet) - 1] = '\0';

  // Load per-counter settings

//  char key[32];
//   for (int i = 0; i < NUM_COUNTERS; i++) {
    // Load tên
    // snprintf(key, sizeof(key), "counter%dName", i + 1);
    // String name = doc[key] | "";
    // if (name.length() == 0) {
    //   snprintf(settings.counterName[i], 32, "Counter %d", i + 1);
    // } else {
    //   strncpy(settings.counterName[i], name.c_str(), 31);
    //   settings.counterName[i][31] = '\0';
    // }
    
    // // Load enabled
    // snprintf(key, sizeof(key), "counter%dEnabled", i + 1);
    // if (doc.containsKey(key)) {
    //   bool enabled = doc[key];
    //   settings.counterEnabled[i] = enabled;
    //   Serial.printf("  Loaded counter%d enabled: %d\n", i+1, enabled);
    // } else {
    //   Serial.printf("  Using default counter%d enabled: %d\n", i+1, settings.counterEnabled[i]);
    // }
    
    // Load filter
    // snprintf(key, sizeof(key), "counter%dFilter", i + 1);
    // if (doc.containsKey(key)) {
    //   // settings.counterFilter[i] = doc[key];
    //   settings.debounceTime = doc["debounceTime"] | 200; 
    // }
    
    // Load multiple
    // snprintf(key, sizeof(key), "counter%dMultiple", i + 1);
    // if (doc.containsKey(key)) {
    //   settings.counterMultiple[i] = doc[key];
    // }
    
    // Load result riêng
  //   snprintf(key, sizeof(key), "counter%dResult", i + 1);
  //   settings.counterResult[i] = doc[key] | 0;
  // }

  Serial.println("[Config] Loaded successfully");
  Serial.printf("  Line: %s | Device: %d | Plan Multiple: %d | Counter Multiple: %d\n", cfg.lineName, cfg.Device, settings.planMultiple, settings.counterMultiple);
  
  return true;
}

// ============================================
// SAVE CONFIG - Rewritten for process_counter
// ============================================

bool saveProjectConfig(const WifiConfig &cfg) {
  StaticJsonDocument<1024> doc;

  // Save WiFi Config
  doc["lineName"] = cfg.lineName;
  doc["Device"] = cfg.Device;
  doc["password"] = cfg.password;

  // Save Counter Settings
  // doc["plan"] = settings.plan;
  // doc["result"] = settings.result;
  // doc["planSet"] = settings.planSet;
  // doc["resultSet"] = settings.resultSet;

  doc["wifiSsid"] = settings.ssid;
  doc["wifiPassword"] = settings.password;
  doc["staticIP"] = settings.staticIP;
  doc["gateway"] = settings.gateway;
  doc["subnet"] = settings.subnet;
  doc["planMax"] = settings.planMax;
  doc["pcsPerHour"] = settings.pcsPerHour;
  doc["planDelay"] = settings.planDelay;
  // doc["debounceDelay"] = settings.debounceDelay;
  // doc["debug"] = settings.debug;
  // doc["counter1Enabled"] = settings.counter1Enabled;
  // doc["counter2Enabled"] = settings.counter2Enabled;
  // doc["counter3Enabled"] = settings.counter3Enabled;
  doc["debounceTime"] = settings.debounceTime;
  // doc["planRunning"] = settings.planRunning; 
  // Load per-counter settings
  // char key[32];
  // for (int i = 0; i < NUM_COUNTERS; i++) {
    // Save tên
    // snprintf(key, sizeof(key), "counter%dName", i + 1);
    // doc[key] = settings.counterName[i];
    
    // // Save enabled
    // snprintf(key, sizeof(key), "counter%dEnabled", i + 1);
    // doc[key] = settings.counterEnabled[i];
    
    // // Save filter
    // // snprintf(key, sizeof(key), "counter%dFilter", i + 1);
    // // doc[key] = settings.counterFilter[i];
    
    // // Save multiple
    // snprintf(key, sizeof(key), "counter%dMultiple", i + 1);
    // doc[key] = settings.counterMultiple[i];
    
    // Save result riêng
  //   snprintf(key, sizeof(key), "counter%dResult", i + 1);
  //   doc[key] = settings.counterResult[i];
  // }
  File file = LittleFS.open(CONFIG_FILE, "w");
  if (!file) {
    Serial.println("[Config] Failed to open file for writing");
    return false;
  }
  size_t bytesWritten = serializeJson(doc, file);
  file.close();

  if (bytesWritten == 0) {
    Serial.println("[Config] Failed to write JSON");
    return false;
  }

  Serial.println("[Config] Saved successfully");
  Serial.printf("  Line: %s | Device: %d |Debounce: %d ms\n", cfg.lineName, cfg.Device, settings.debounceTime);
  Serial.printf("  WiFi SSID: '%s' | Static IP: %s\n", settings.ssid, settings.staticIP);
  // Serial.printf("  Plan: %d | Result: %d\n", settings.plan, settings.result);
  // Serial.printf("  Debounce: %d ms (shared)\n", settings.debounceTime);
  
  return true;
}


void initProjectConfig() {
  if (!LittleFS.begin(true)) {
    Serial.println("[LittleFS] Mount failed, formatting...");
    LittleFS.format();
    if (!LittleFS.begin(true)) {
      Serial.println("[LittleFS] Format failed!");
      return;
    }
  }
  Serial.println("[LittleFS] Mounted successfully");

  // // XÓA FILE CŨ (CHỈ LÀM 1 LẦN)
  // if (LittleFS.exists(CONFIG_FILE)) {
  //   LittleFS.remove(CONFIG_FILE);
  //   Serial.println("[Config] Old config deleted - will create new one");
  // }

  // Try to load existing config
  if (!loadProjectConfig(WifigConfig)) {
    Serial.println("[Config] Creating default config");
    
    // Set defaults
    strcpy(WifigConfig.lineName, "Line1");
    WifigConfig.Device = 1;
    strcpy(WifigConfig.password, "1"); 
    
    // Save defaults
    saveProjectConfig(WifigConfig);
  }
}

void SetupProcessCounter() {
  pinMode(LED_PLAN_RUNNING, OUTPUT);
  digitalWrite(LED_PLAN_RUNNING, LOW);
    
    Serial.println("[Counter] LED Plan Running initialized");
  // Configure input pins
  pinMode(inputCount1, INPUT_PULLUP);
  pinMode(inputCount2, INPUT_PULLUP);
  pinMode(inputCount3, INPUT_PULLUP);
  // pinMode(inputReset, INPUT_PULLUP);

  // Init pin map / hardware
  PinMapInit();
  initProjectConfig();
  initDefaultSettings();

  // EEPROM
  initEEPROM(); 
  loadFromEEPROM();
  Serial.printf("[Setup] EEPROM loaded: plan=%d, result=%d\n", 
                settings.plan, settings.result);
  
  bool needSave = false;
  
  if (settings.plan > settings.planMax) {
    // Serial.printf("[Setup] Plan %d > planMax %d, clamping...\n", 
    //               settings.plan, settings.planMax);
    settings.plan = settings.planMax;
    needSave = true;
  }
  
  if (settings.result > settings.planMax) {
    // Serial.printf("[Setup] Result %d > planMax %d, clamping...\n", 
    //               settings.result, settings.planMax);
    settings.result = settings.planMax;
    needSave = true;
  }
  
  if (needSave) {
    saveToEEPROM();
    Serial.println("[Setup] EEPROM updated after validation");
  }

  // 7-seg config
  segPin.segData1 = DATA1;
  segPin.segData2 = DATA2;
  segPin.segData3 = DATA3;
  segPin.segSHCP  = SHCP;
  segPin.segSTCP  = STCP;

  // Test display
  PrintSeg(Seg[0], Seg[0], Seg1[0]);
  latch();
    Serial.println("\n========== COUNTER CONFIG ==========");
  for (int i = 0; i < NUM_COUNTERS; i++) {
    // Serial.printf("Counter%d: Name='%s' Enabled=%d Filter=%d Multi=%d Result=%d\n",
    //               i+1,
    //               // settings.counterName[i],
    //               // settings.counterEnabled[i],
    //               // settings.counterFilter[i],
    //               settings.debounceTime,
    //               // settings.counterMultiple[i],
    //               settings.counterResult[i]);
    Serial.printf("Counter%d: Result=%d\n",
                  i+1,
                  settings.counterResult[i]);
  }
  Serial.println("=====================================\n");

  Serial.println("[ProcessCounter] Setup done");
}

void LoopProcessCounter() {
  if (needSaveConfig) {
    saveProjectConfig(WifigConfig);
    needSaveConfig = false;
    Serial.println("[Config] Saved from flag");
  }
  processSerialCommand();
  processAutoIncrement();  // Auto increment plan
  processCounter();        // Counter logic
  updateDisplay();         // 7-seg update
  saveToEEPROM();          // EEPROM (đã có điều kiện chặn)
}
