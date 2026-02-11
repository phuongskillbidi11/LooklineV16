#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <SPIFFS.h>
#include <Arduino.h>
// #include "main.h"
#include "connsole.h"
Console console;

#include "7Seg.h"
///////////////////////////////////// header file \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\/
  #define X0 32
  #define X1 35  
  //Counter0
  #define X2 34
  //Counter1
  #define X3 39
  //learning
  #define X4 36
// ====================== Settings structure ======================
struct Settings {
  char ssid[32];
  char password[32];
  char staticIP[16];
  char gateway[16];
  char subnet[16];

  int plan;
  int planSet;
  int result;
  int resultSet;
  int planMax;
  int pcsPerHour;
  unsigned long planDelay;
  unsigned long debounceDelay;
  bool debug;
};
//////////////////////////////////////// global var \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\//
  
  int CountOT_m = 0;
  int CountOT_Hm = 0;
  int CountOT_Lm = 0;

  uint8_t SHCP = 0;
  uint8_t STCP = 0;
  //////////////////
  uint8_t DATA1 = 0;
  //////////////////
  uint8_t DATA2 = 0;
  /////////////////
  uint8_t DATA3 = 0;
  
  ////// LED
  uint8_t Signal_LED = 0;
  uint8_t Startus_LED = 0;
  uint8_t M0 = 0;
  uint8_t M1 = 0;


// ====================== Default settings ======================
Settings settings = { 
  "I-Soft", "i-soft@2023", " ", "192.168.1.1", "255.255.255.0", 
  0, 1, 0, 0, 9999, 450, 1000, 200, false }; 
const char SETTINGS_PATH[] = "/settings.bin";
// ====================== I/O pins ======================

const int inputCount1 = X1;
const int inputCount2 = X3;
const int inputReset  = X0;

// ====================== Runtime vars ======================
volatile unsigned long lastCount1 = 0;
volatile unsigned long lastCount2 = 0;
unsigned long lastResetPress = 0;
unsigned long lastPlanTime = 0;
bool planRunning = false;
bool debug = true;

//////////////////////////////////////////////////////////////////////////////////////////

// ====================== Web & WS ======================
AsyncWebServer server(80);
AsyncWebSocket ws("/ws");
bool connected = false;
// ====================== SPIFFS load/save ======================
bool loadSettings() {
  if ( !SPIFFS.begin( true ) ) { Serial.println( "SPIFFS mount failed" ); return false; }
  if ( !SPIFFS.exists( SETTINGS_PATH ) ) { Serial.println( "No settings file, using defaults" ); return false; }
  File f = SPIFFS.open( SETTINGS_PATH, "r" );
  if ( !f ) { Serial.println( "Failed open settings file" ); return false; }
  if ( f.read( ( uint8_t* ) &settings, sizeof( Settings ) ) != sizeof( Settings ) ) {
    Serial.println( "Settings file read size mismatch" ); f.close(); return false;
  }
  f.close();
  Serial.println( "Settings loaded from SPIFFS" );
  Serial.printf( "SSID: %s, PASSWORD: %s, Plan: %d, Result: %d\n", settings.ssid, settings.password, settings.plan, settings.result );
  return true;
}

bool saveSettings() {
  File f = SPIFFS.open( SETTINGS_PATH, "w" );
  if ( !f ) { Serial.println( "Failed to open settings file for write" ); return false; }
  f.write( ( uint8_t* ) &settings, sizeof( Settings ) );
  f.close();
  Serial.println( "Settings saved to SPIFFS" );
  delay(100);
  loadSettings();
  return true;
}

// ====================== Web template ======================
String processor(const String &var){

  if(var == "PLAN")       return String( settings.plan );
  if(var == "RESULT")     return String( settings.result );
  if(var == "PLANSET")    return String( settings.planSet);
  if(var == "RESULTSET")  return String( settings.resultSet);
  if(var == "PLANMAX")    return String( settings.planMax);
  if(var == "PCS")        return String( settings.pcsPerHour);
  if(var == "PLANDELAY")  return String( settings.planDelay);
  if(var == "SSID")       return String( settings.ssid);
  if(var == "PASSWORD")   return String( settings.password);
  if(var == "IP")         return String( settings.staticIP);
  if(var == "GATEWAY")    return String( settings.gateway);
  if(var == "SUBNET")     return String( settings.subnet);
  if(var == "DEBOUNCE")   return String( settings.debounceDelay);
  if(var == "DEBUG")  return settings.debug ? "checked" : "";
  return String();
}

// ====================== Embedded HTML page ======================
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset = "utf-8">
<title>Production Counter</title>
<meta name = "viewport" content = "width = device-width, initial-scale = 1">
<style>
body {font-family:Arial, Helvetica, sans-serif; background:#f7f7f7; margin: 0; padding: 0;}
.topbar {background:#fff; border-bottom: 1px solid #e6e6e6; padding: 10px 16px; display: flex; justify-content: flex-end; gap:20px;}
.info .label{color:#666; margin-right: 6px;}
.info .val{font-weight: 600; color:#1b8e3a;}
.container{max-width: 960px; margin: 24px auto;}
.center{text-align: center; margin-bottom: 18px;}
.title{font-size: 28px; color:#333; margin-bottom: 10px;}
.controls{display: flex; gap: 12px; justify-content: center; align-items: center; margin-bottom: 16px;}
.btn{padding: 10px 14px; border: none; border-radius: 6px; font-weight: 600; cursor: pointer;}
.btn-start{background:#f0ad4e; color:#fff;}
.btn-stop{background:#d9534f; color:#fff;}
.card{background:#fff; border-radius: 6px; box-shadow: 0 6px 18px rgba(0,0,0,0.05); padding: 18px;}
table.settings{width: 100%; border-collapse: collapse; margin: 0 auto;}
table.settings th,td{padding:10px 8px;border:1px solid #eee;}
table.settings th{background:#fafafa;width:30%;}
input[type = "number"], input[type = "text"]{padding:8px 10px;border:1px solid #ccc;border-radius:4px;min-width:140px;}
.muted{color:#888;}
</style>
</head>
<body>
<div class = "topbar">
  <div class = "info"><span class = "label">Plan:</span><span id = "top_plan" class = "val">%PLAN%</span></div>
  <div class = "info"><span class = "label">Result:</span><span id = "top_result" class = "val">%RESULT%</span></div>
</div>

<div class = "container">
  <div class = "center">
    <div class = "title">Production Counter</div>
    <div class = "controls">
      <button id = "startBtn" class = "btn btn-start">▶ Start</button>
      <button id = "stopBtn" class = "btn btn-stop">⏻ Stop</button>
      <button id = "resetBtn" class = "btn btn-stop">🔄 Reset</button>
    </div>
  </div>

  <div class = "card">
    <table class = "settings">
      <tr><th>Plan</th><td><input id = "plan" type = "number" value = "%PLAN%"></td></tr>
      <tr><th>Plan Set</th><td><input id = "planSet" type = "number" value = "%PLANSET%"></td></tr>
      <tr><th>Result</th><td><input id = "result" type = "number" value = "%RESULT%"></td></tr>
      <tr><th>Result Set</th><td><input id = "resultSet" type = "number" value = "%RESULTSET%"></td></tr>
      <tr><th>Plan Max</th><td><input id = "planMax" type = "number" value = "%PLANMAX%"></td></tr>
      <tr><th>PCS/h</th><td><input id = "pcsPerHour" type = "number" value = "%PCS%"></td></tr>
      <tr><th>Plan Delay (ms)</th><td><input id = "planDelay" type = "number" value = "%PLANDELAY%"></td></tr>
      <tr><th>Debounce (ms)</th><td><input id = "debounce" type = "number" value = "%DEBOUNCE%"></td></tr>
      <tr><th>SSID</th><td><input id = "ssid" type = "text" value = "%SSID%"></td></tr>
      <tr><th>Password</th><td><input id = "password" type = "text" value = "%PASSWORD%"></td></tr>
      <tr><th>Static IP / Gateway / Subnet</th>
        <td>
          <input id = "staticIP" type = "text" value = "%IP%">
          <input id = "gateway" type = "text" value = "%GATEWAY%">
          <input id = "subnet" type = "text" value = "%SUBNET%">
        </td>
      </tr>
      <tr><th>debug</th>
        <td>
          <input id = "debug" type = "checkbox" %DEBUG%>
          <span class = "muted">Enable periodic logging to console</span>
        </td>
      </tr>
      <tr><th>Save / Apply</th>
        <td>
          <button class = "btn btn-start" onclick = "saveAll()">💾 Save All</button>
          <div id = "saveStatus" class = "muted" style = "margin-top: 8px; "></div>
        </td>
      </tr>
    </table>
      <h3>Console Output</h3>
      <textarea id="consoleOutput" style="background:#000; color:#0f0; padding:10px; height:200px; overflow-y:scroll;"></textarea>
  </div>
</div>

<script>
const ws = new WebSocket(`ws://${window.location.hostname}/ws`);
ws.onopen = ()=>console.log("WebSocket connected");
ws.onclose = ()=>setTimeout(()=>location.reload(), 2000);
ws.onmessage = e=>{
  try{
    const msg = JSON.parse(e.data);
    if ('plan' in msg) {
      document.getElementById('top_plan').innerText = msg.plan;
      if (document.activeElement.id !== "plan" && document.activeElement.id !== "result") {
        document.getElementById('plan').value = msg.plan;
      }
    }

    if ('result' in msg) {
      document.getElementById('top_result').innerText = msg.result;
      if (document.activeElement.id !== "result") {
        document.getElementById('result').value = msg.result;
      }
    }

    // Handle console messages
    if ('console' in msg) {
      console.log("Console:", msg.console);
      const consoleOutput = document.getElementById('consoleOutput');
      consoleOutput.innerText += msg.console + "\n";
      consoleOutput.scrollTop = consoleOutput.scrollHeight;
    }

  }catch(err){
    console.log("WS msg error",err);
  }
};

document.getElementById("startBtn").onclick =()=>ws.send(JSON.stringify({cmd:"start"}));
document.getElementById("stopBtn").onclick =()=>ws.send(JSON.stringify({cmd:"stop"}));
document.getElementById("resetBtn").onclick =()=>ws.send(JSON.stringify({cmd:"reset"}));


function saveAll(){
  const fields = ["plan","planSet","result","resultSet","planMax","pcsPerHour","planDelay","debounce","ssid","password","staticIP","gateway","subnet","debug"];
  const form = new FormData();
  fields.forEach(f=>{
    if(f === "debug"){
      form.append(f, document.getElementById("debug").checked ? "1" : "0");
    } else {
      form.append(f, document.getElementById(f).value);
    }
  });
  fetch("/saveConfig",{method:"POST",body:form})
  .then(r=>r.text())
  .then(t=>{document.getElementById("saveStatus").innerText = t; setTimeout(()=>document.getElementById("saveStatus").innerText="",2500);})
  .catch(err=>alert("Save failed: "+err));
}
</script>
</body>
</html>
)rawliteral";


// ====================== WebSocket ======================
void handleWsMessage(void *arg,uint8_t *data,size_t len){
  AwsFrameInfo *info = (AwsFrameInfo*)arg;
  if(!( info->final && info->index == 0 && info->len == len && info->opcode == WS_TEXT )) return;
  data[len] = 0;
  String msg = (char*)data;
  if (debug) Serial.printf ( "Socket msg: %s" , msg );

  if( msg.indexOf ( "start" ) >=0 ) planRunning = true;
  else if( msg.indexOf( "stop" ) >=0 ) planRunning = false;
  else if (msg.indexOf("reset") >= 0) {
    settings.plan = 0;
    settings.result = 0;
    saveSettings();
    ws.textAll("{\"plan\":0,\"result\":0}");
    Serial.println("Reset plan and result to 0");
  }

}

void onEvent(AsyncWebSocket *serverPtr, AsyncWebSocketClient *client,
             AwsEventType type, void *arg,uint8_t *data,size_t len){
  if( type == WS_EVT_CONNECT ) {
    connected = true;
  } else if ( type == WS_DISCONNECTED ) {
    connected = false;
  } else if ( type == WS_EVT_DATA ) handleWsMessage(arg,data,len);
}

void initWebSocket(){ ws.onEvent(onEvent); server.addHandler(&ws); }

// ====================== ISR ======================
void IRAM_ATTR count1_ISR(){
  unsigned long now = millis();
  if ( now-lastCount1 > settings.debounceDelay ) {
    settings.result++; lastCount1 = now;
    Serial.printf("Count1 detected. New result: %d\n", settings.result);
    Serial.printf("Setting debounce delay to %lu ms\n", settings.debounceDelay);
  }
  Serial.printf("Count1 ISR triggered at %lu ms\n", now-lastCount1);
}

void IRAM_ATTR count2_ISR(){
  unsigned long now = millis();
  if( now-lastCount2 > settings.debounceDelay ) {
    settings.result++; lastCount2 = now;
    Serial.printf("Count2 detected. New result: %d\n", settings.result);
    Serial.printf("Setting debounce delay to %lu ms\n", settings.debounceDelay);
  }
  Serial.printf("Count2 ISR triggered at %lu ms\n", now-lastCount2);
}

void checkResetLongPress(){
  static bool pressed = false;
  if(digitalRead(inputReset) == LOW){
    if(!pressed){ lastResetPress = millis(); pressed = true; }
    else if(millis()-lastResetPress > 2000){
      settings.result = 0; settings.plan = 0; pressed = false; 
    }
  } else pressed = false;
}

// #include "wifi_func.h"
void connectWiFi(){
  WiFi.mode(WIFI_STA);
  if ( String(settings.staticIP) != " " ) {
    IPAddress localIP, gateway, subnet;
    localIP.fromString( String(settings.staticIP) );
    gateway.fromString( String(settings.gateway) );
    subnet.fromString( String(settings.subnet) );
    WiFi.config( localIP, gateway, subnet );
  }
  WiFi.begin( settings.ssid, settings.password );
  Serial.print( "Connecting to WiFi" );
  while ( WiFi.status() != WL_CONNECTED ) {
    delay( 500 );
    Serial.print( "." );
  }
  Serial.println( "" );
  Serial.print( "Connected! IP address: " );
  Serial.println( WiFi.localIP() );
}

// ====================== Routes ======================
void setupRoutes(){
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){ request->send_P( 200, "text/html", index_html, processor); });
  server.on("/getConfig", HTTP_GET, [](AsyncWebServerRequest *request){
    String json = "{\"ssid\":\"" + String(settings.ssid) + "\",\"password\":\"" + String(settings.password) + "\",\"staticIP\":\"" + String(settings.staticIP) + "\",\"gateway\":\"" + String(settings.gateway) + "\",\"subnet\":\"" + String(settings.subnet) + "\",\"plan\":" + String(settings.plan) + ",\"planSet\":" + String(settings.planSet) + ",\"result\":" + String(settings.result) + ",\"resultSet\":" + String(settings.resultSet) + ",\"planMax\":" + String(settings.planMax) + ",\"pcsPerHour\":" + String(settings.pcsPerHour) + ",\"planDelay\":" + String(settings.planDelay) + ",\"debounce\":" + String(settings.debounceDelay) + " ,\"debug\":" + String(settings.debug ? "true" : "false") + "}";
    request->send(200, "application/json", json);
  });
  server.on( "/saveConfig", HTTP_POST, [](AsyncWebServerRequest *request){
    for(String f: {"ssid","password","staticIP","gateway","subnet","plan","planSet","result","resultSet","planMax","pcsPerHour","planDelay","debounce","debug"}){
      if(request->hasParam(f, true)){
        String v = request->getParam(f, true)->value();
        if(f == "ssid")           strncpy(settings.ssid, v.c_str(), sizeof(settings.ssid));
        else if(f == "password")  strncpy(settings.password, v.c_str(), sizeof(settings.password));
        else if(f == "staticIP")  strncpy(settings.staticIP, v.c_str(), sizeof(settings.staticIP));
        else if(f == "gateway")   strncpy(settings.gateway,v.c_str(), sizeof(settings.gateway));
        else if(f == "subnet")    strncpy(settings.subnet, v.c_str(), sizeof(settings.subnet));
        else if(f == "plan")          settings.plan = v.toInt();
        else if(f == "planSet")       settings.planSet = v.toInt();
        else if(f == "result")        settings.result = v.toInt();
        else if(f == "resultSet")     settings.resultSet = v.toInt();
        else if(f == "planMax")       settings.planMax = v.toInt();
        else if(f == "pcsPerHour")    settings.pcsPerHour = v.toInt();
        else if(f == "planDelay")     settings.planDelay = v.toInt();
        else if(f == "debounce"){ settings.debounceDelay = v.toInt();
          Serial.printf("Updated debounce delay to %d ms\n", settings.debounceDelay);
        }
        else if(f == "debug")         settings.debug = (v == "1" || v == "true");
      }
    }
    saveSettings();
    request->send( 200,"text/plain","Saved" );
  });
  server.begin();
}

void PinMapInit() {
int ModuleType = 2;
// CONFIG::read_byte(EP_EEPROM_MODULE_TYPE, &ModuleType);
Serial.println("ModuleType:" + String(ModuleType));
// Serial.println("Role:" + String(role));
//lookline main V14
  uint8_t MapPin0[10] = {25,26, 2,15,19,27,13,22,21, 4};// main board lookline V14
  for(byte i = 0 ; i < 10; i++){MapPin[i] = MapPin0[i];}

  SHCP = MapPin[0];
  STCP = MapPin[1];
  DATA1 = MapPin[2];
  DATA2 = MapPin[3];
  DATA3 = MapPin[4];
  Signal_LED = MapPin[5];
  Startus_LED = MapPin[6];
  M0 = MapPin[7];
  M1 = MapPin[8];
  // PWR = MapPin[9];

  // if(LooklineDebug)LOGLN("pinmap --- SHCP:" + String(SHCP) + " STCP:" + String(STCP)  + " DATA1:" + String(DATA1)   + " DATA2:" + String(DATA2) + " DATA3:" + String(DATA3) + " M0:" + String(M0) + " M1:" + String(M1) + " X0:" + String(X0)  + " X1:" + String(X1) + " X2:" + String(X2)  + " X3:" + String(X3)  + " X4:" + String(X4) + " Status_LED:" + String(Startus_LED) + " Signal_LED:" + String(Signal_LED) ) ;

  // pinMode(PWR, OUTPUT);
  // digitalWrite(PWR, HIGH);

  pinMode(SHCP, OUTPUT);
  pinMode(STCP, OUTPUT);
  pinMode(DATA1, OUTPUT);
  pinMode(DATA2, OUTPUT);
  pinMode(DATA3, OUTPUT);
  pinMode(M0, OUTPUT);
  pinMode(M1, OUTPUT);
  pinMode(0, INPUT_PULLUP);
  // pinMode(X0, INPUT_PULLUP);
  // pinMode(X1, INPUT_PULLUP);
  // pinMode(X2, INPUT_PULLUP);
  // pinMode(X3, INPUT_PULLUP);
  // pinMode(X4, INPUT_PULLUP);
  
  //SW_Mode

  pinMode(Signal_LED, OUTPUT);
  pinMode(Startus_LED,OUTPUT);
}

void caculaOT()
{
  float nums = 0;
  if (settings.plan > settings.result && settings.pcsPerHour > 0)
  {
    //Debug_Ser.println("Step1");
    CountOT_m = (settings.plan - settings.result)*100;
    //Debug_Ser.println("Step2");
    nums = CountOT_m / settings.pcsPerHour;
    //Debug_Ser.println("Step3");
  //Debug_Ser.println(nums);
    CountOT_Hm = nums / 100;
    //Debug_Ser.println("Step4");
    CountOT_Lm = nums - (CountOT_Hm * 100);
    //Debug_Ser.println("Step5");
  }
  else
  {
    CountOT_m = 0;
    CountOT_Hm = 0;
    CountOT_Lm = 0;
  //ActionOT = CountOT;
  }
}

// ====================== Setup ======================
void setup() {
  Serial.begin(9600);
  pinMode( inputCount1, INPUT_PULLUP );
  pinMode( inputCount2, INPUT_PULLUP );
  pinMode( inputReset, INPUT_PULLUP );
  // attachInterrupt( digitalPinToInterrupt( inputCount1 ), count1_ISR, FALLING );
  // attachInterrupt( digitalPinToInterrupt( inputCount2 ), count2_ISR, FALLING );

  bool settings_status = loadSettings ();
  if ( !settings_status ) saveSettings ();
  connectWiFi ();
  initWebSocket ();   
  setupRoutes ();
  debug = settings.debug;
  PinMapInit();
  PrintSeg(Seg[0], Seg[0], Seg1[0]);latch();
}

void checkRSSI(){
  static unsigned long lastCheck = 0;
  if( millis()-lastCheck > 10000 ) {
    lastCheck = millis();
    long rssi = WiFi.RSSI();
    if( debug && connected ) console.consolePrintf(&ws, "WiFi RSSI: %ld dBm\n", rssi);
  }
}
long lastimeSent = millis();
long lastimeDisplay = millis();
// ====================== Loop ======================
void loop() {
ws.cleanupClients();

    unsigned long now = millis();
  if ( planRunning ) {
    if ( now - lastPlanTime >= settings.planDelay) {
      lastPlanTime = now;
      settings.plan += settings.planSet;
      if ( debug ) Serial.printf ( "Plan: %d | planset: %d\n " , settings.plan, settings.planSet );
    }
  }

  if (now - lastimeSent >= 1000) {
    lastimeSent = now;
      // if(debug)Serial.println("Sent msg to socket");
      String msg = "";
      msg = "{\"plan\": " + String(settings.plan) + ", \"result\": " + String(settings.result) + "}";
      if ( connected ) ws.textAll (msg);
  }

  if (now - lastimeDisplay >= 200) {
    lastimeDisplay = now;
      // if(debug)Serial.println("Update display");
      caculaOT();
      displays(settings.plan, settings.result, CountOT_Hm, CountOT_Lm, DATA1, DATA2, DATA3, SHCP, STCP, 0, 0, 0);
  }
  checkRSSI();

}

