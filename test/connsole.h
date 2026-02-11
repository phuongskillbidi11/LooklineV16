#ifndef CONSOLE_H
#define CONSOLE_H

#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

class Console {
private:
    AsyncWebSocket* webSocket;
    AsyncWebServer* server;

public:
    static void consoleSetup(AsyncWebSocket* socket, AsyncWebServer* server) {
        if (socket && server) {
            socket->onEvent([](AsyncWebSocket* server, AsyncWebSocketClient* client, 
                AwsEventType type, void* arg, uint8_t* data, size_t len) {
                // Handle WebSocket events if needed
                switch (type) {
                    case WS_EVT_CONNECT:
                        // Client connected
                        break;
                    case WS_EVT_DISCONNECT:
                        // Client disconnected
                        break;
                    case WS_EVT_DATA:
                        // Data received
                        break;
                    case WS_EVT_ERROR:
                        // Error occurred
                        break;
                }
            });
            server->addHandler(socket);
        }
    }

    static void consolePrintf(AsyncWebSocket* socket, const char* format, ...) {
        char buffer[256];
        va_list args;
        va_start(args, format);
        vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);
        
        if (socket) {
            char jsonBuffer[512];
            snprintf(jsonBuffer, sizeof(jsonBuffer), "{\"console\":\"%s\"}", buffer);
            socket->textAll(jsonBuffer);
        }
    }
};

#endif // CONSOLE_H