#pragma once
#include <Arduino.h>
#include "display_manager.h"

class NetManager {
public:
  void begin(DisplayManager& display);
  void loop(DisplayManager& display);

  bool isConnected() const;
  bool isTimeSynced() const;

private:
  void connectWifi(DisplayManager& display, bool showStatus);
  void startTimeSync(DisplayManager& display);
  void checkForOtaUpdate(DisplayManager& display);
  static bool remoteVersionIsNewer(const String& remote, const String& current);

  unsigned long _lastWifiAttempt = 0;
  unsigned long _lastNtpAttempt = 0;
  unsigned long _lastOtaCheck = 0;
  bool _timeSyncStarted = false;
};
