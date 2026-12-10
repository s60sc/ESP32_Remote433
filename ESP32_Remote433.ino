/*
  Receive and transmit protocol used by Dooya tubular motors

  Capture and transmit unknown protocols

  s60sc 2025
*/

#include "appGlobals.h"

void setup() { 
  bool res = utilsStartup();
  // start webserver
  if (startNetwork()) {
    if (res) {
      // start rest of services
      appSetup();
      checkMemory();
    }
  }
  checkAppReady();
}

void loop() {
  // confirm not blocked in setup
  LOG_INF("=============== Total tasks: %u ===============\n", uxTaskGetNumberOfTasks() - 1);
  delay(1000);
  vTaskDelete(NULL); // free 8k ram
}
