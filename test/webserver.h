#ifndef WEBSERVER_H
#define WEBSERVER_H

#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include "process_counter.h"  // để access Settings

// Extern objects (định nghĩa trong webserver.cpp)
extern AsyncWebServer server;
extern AsyncWebSocket ws;
extern bool connected;

// Functions
void initWebServer();
void initWebSocket();
void setupRoutes();
String processor(const String &var);

// WebSocket handlers
void handleWsMessage(void *arg, uint8_t *data, size_t len);
void onEvent(AsyncWebSocket *srv, AsyncWebSocketClient *client,
             AwsEventType type, void *arg, uint8_t *data, size_t len);

#endif