#include "utils.h"

void safeDelay(unsigned long ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {
    delay(1);
    // yield to background tasks
  }
}
