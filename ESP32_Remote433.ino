/*
  Receive and transmit protocol used by Dooya tubular motors

  Capture and transmit unknown protocols

  s60sc 2025
*/

#include "appGlobals.h"

void setup() { 
  logSetup();
  // prep data storage
  if (startStorage()) loadConfig(); 

#ifdef DEV_ONLY
  devSetup();
#endif

  // connect network (WiFi or Ethernet per config)
  startNetwork();
  if (startWebServer()) {
    // start rest of services
    appSetup();
    checkMemory();
  }
}

void loop() {
  // confirm not blocked in setup
  LOG_INF("=============== Total tasks: %u ===============\n", uxTaskGetNumberOfTasks() - 1);
  delay(1000);
  vTaskDelete(NULL); // free 8k ram
}
