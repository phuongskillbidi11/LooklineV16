#ifndef PROCESS_COUNTER_H
#define PROCESS_COUNTER_H

#include <Arduino.h>

#define X0 32
#define X1 35
#define X2 34
#define X3 39
#define X4 36


#define NUM_COUNTERS 3

struct WifiConfig {
    char lineName[32];
    uint8_t Device;
    char password[32];
};

extern WifiConfig WifigConfig;

extern uint8_t SHCP, STCP, DATA1, DATA2, DATA3;
extern uint8_t Signal_LED, Startus_LED, M0, M1;
extern int inputCount1, inputCount2, inputCount3;


struct Settings {
  int plan;
  int result;
  
  int planMax;
  int pcsPerHour;
  unsigned long planDelay;
  bool debug;
  
  char ssid[32];
  char password[32];
  char staticIP[16];
  char gateway[16];
  char subnet[16];

  
  uint16_t debounceTime;  // DEBOUNCE CHUNG CHO 3 COUNTER
  bool planRunning;
  uint8_t planMultiple;
  uint8_t counterMultiple;
  bool displayEnabled; 
  // PER-COUNTER CONFIG
  // char     counterName[NUM_COUNTERS][32];
  // bool     counterEnabled[NUM_COUNTERS];
  // uint8_t  counterMultiple[NUM_COUNTERS];
  int      counterResult[NUM_COUNTERS];

};

extern Settings settings;
extern int CountOT_m, CountOT_Hm, CountOT_Lm;


void PinMapInit();
void calculateOT();
bool initEEPROM();
void saveToEEPROM();
void loadFromEEPROM();
bool loadProjectConfig(WifiConfig &cfg);
bool saveProjectConfig(const WifiConfig &cfg);
void initProjectConfig();
void processCounter();
void updateDisplay();
void processAutoIncrement();
void processSerialCommand();
void SetupProcessCounter();
void LoopProcessCounter();
void updateBySocket();

extern bool needSaveConfig;
#endif