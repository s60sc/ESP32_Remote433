// Global Remote433 declarations
//
// s60sc 2025

#pragma once
#include "globals.h"

#define ALLOW_SPACES false // set true to allow whitespace in configs.txt key values

// web server ports
#define HTTP_PORT 80 // app access
#define HTTPS_PORT 443 // secure app access


/*********************** Fixed defines leave as is ***********************/ 
/** Do not change anything below here unless you know what you are doing **/

#define DEBUG_MEM false // leave as false
#define FLUSH_DELAY 0 // for debugging crashes
#define DBG_ON false // esp debug output
#define DBG_LVL ESP_LOG_ERROR // level if DBG_ON true: ESP_LOG_ERROR, ESP_LOG_WARN, ESP_LOG_INFO, ESP_LOG_DEBUG, ESP_LOG_VERBOSE
#define DOT_MAX 50
#define HOSTNAME_GRP 0
#define USE_IP6 false

#define APP_TITLE "Remote433"
#define APP_NAME ("ESP32_" APP_TITLE) // max 15 chars
#define APP_VER "1.1"

#define HTTP_CLIENTS 2 // http, ws
#define MAX_STREAMS 0
#define INDEX_PAGE_PATH DATA_DIR "/" APP_TITLE HTML_EXT
#define FILE_NAME_LEN 64
#define IN_FILE_NAME_LEN 128
#define JSON_BUFF_LEN (1024 * 4) // set big enough to hold json string
#define MAX_CONFIGS 60 // > number of entries in appConfig string + 5
#define GITHUB_PATH ("/s60sc/ESP32_" APP_TITLE "/main")

#define STORAGE LittleFS // One of LittleFS or SD_MMC
#define RAMSIZE (1024 * 8) 
#define CHUNKSIZE (1024 * 4)
#define MIN_RAM 8 // min object size stored in ram instead of PSRAM default is 4096
#define MAX_RAM 4096 // max object size stored in ram instead of PSRAM default is 4096
#define TLS_HEAP (64 * 1024) // min free heap for TLS session
#define WARN_HEAP (32 * 1024) // low free heap warning
#define WARN_ALLOC (16 * 1024) // low free max allocatable free heap block
#define MAX_ALERT 1024

#define INCLUDE_SMTP false    // smtp.cpp (email)
#define INCLUDE_MQTT false    // mqtt.cpp
#define INCLUDE_TGRAM false   // telegram.cpp
#define INCLUDE_CERTS false   // certificates.cpp (https and server certificate checking)
#define INCLUDE_WEBDAV false   // webDav.cpp (WebDAV protocol)

// to determine if newer data files need to be loaded
#define CFG_VER 2

#ifdef CONFIG_IDF_TARGET_ESP32S3 
#define SERVER_STACK_SIZE (1024 * 8)
#define DS18B20_STACK_SIZE (1024 * 2)
#define STICK_STACK_SIZE (1024 * 4)
#else
#define SERVER_STACK_SIZE (1024 * 4)
#define DS18B20_STACK_SIZE (1024)
#define STICK_STACK_SIZE (1024 * 2)
#endif
#define BATT_STACK_SIZE (1024 * 2)
#define EMAIL_STACK_SIZE (1024 * 6)
#define FS_STACK_SIZE (1024 * 4)
#define LOG_STACK_SIZE (1024 * 3)
#define MQTT_STACK_SIZE (1024 * 4)
#define PING_STACK_SIZE (1024 * 5)
#define SERVO_STACK_SIZE (1024)
#define SUSTAIN_STACK_SIZE (1024 * 4)
#define TGRAM_STACK_SIZE (1024 * 6)
#define TELEM_STACK_SIZE (1024 * 4)
#define UART_STACK_SIZE (1024 * 2)
#define STATUS_STACK_SIZE (1024 * 4)
#define CHECK_STACK_SIZE (1024 * 6)
#define LED_STACK_SIZE (1024 * 2)

// task priorities
#define HTTP_PRI 5
#define TGRAM_PRI 1
#define EMAIL_PRI 1
#define FTP_PRI 1
#define LOG_PRI 1
#define UART_PRI 1
#define BATT_PRI 1
#define STATUS_PRI 1
#define CHECK_PRI 1
#define LED_PRI 1

#define AUXILIARY

/******************** Function declarations *******************/

// global app specific functions

void sendUserCmd(int userAction);

/******************** Global app declarations *******************/

extern const char* appConfig;
enum opModes{NONE, DOOYA_RX, UNKNOWN_RX, DOOYA_TX, CUSTOM_TX};
extern opModes opMode;
// Some Dooya commands send out two message types eg EXTEND1, EXTEND2, but only one is relevant to a specific motor
enum dooyaCommands{NO_ACTION, EXTEND1, EXTEND2, STOP_ACTION, RETRACT1, RETRACT2, TOGGLE_LED1, TOGGLE_LED2, P2_COMMAND, END_CMDS};
enum class DevStatus : uint8_t { READY, STARTING, FAILURE, Count };  // device status shown by LED

extern int txPin; // output pin connected to transmitter
extern int rxPin; // interrupt pin connected to receiver
extern int ledPin; // display HIGH / LOW input and output
extern int extendPin; // input pin to extend canopy
extern int stopPin; // input pin to stop canopy
extern int retractPin; // input pin to retract canopy
extern int lightPin; // input pin to toggle canopy LEDs on / off
extern int p2Pin; // input pin for programming remote
extern int pulseLen; // pulse length in microseconds
extern int syncHighPulses;
extern int syncLowPulses;
extern int longSignalPulse;
extern int shortSignalPulse;
extern int bitLen; // Total data bits in message
extern int msgGap; // separation (ms) between each message sent in command sequence
extern int minSignal; // signals in us below this value are spurious
extern char deviceId[]; // 24 bit ID of device being controlled by remote            
extern char channelData[]; // 8 bits, first 4 bits is channel number (of 15), final bit indicates if multichannel
extern char commandBits[][9]; // 8 bit commands: stop current action, toggle LED on or off, extend awning, retract awning, programming remote / canopy command
extern char trailingBits[][9]; // 8 bit trailer after command bits, not needed
