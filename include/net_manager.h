#pragma once
#include <Arduino.h>

// Optionaler Status-Callback (z. B. zeigt das Display an; im API-Only-Branch
// kann er leer bleiben). Er hält NetManager unabhängig von einer Display-Klasse.
using StatusCb = void (*)(const char* title, const char* subtitle);

class NetManager {
public:
  void begin(const StatusCb& onStatus = nullptr);
  void loop(const StatusCb& onStatus = nullptr);

  bool isConnected() const;
  bool isTimeSynced() const;

private:
  void connectWifi(const StatusCb& onStatus, bool showStatus);
  void startTimeSync(const StatusCb& onStatus);
  void checkForOtaUpdate(const StatusCb& onStatus);
  static bool remoteVersionIsNewer(const String& remote, const String& current);
  static void report(const StatusCb& onStatus, const char* title, const char* subtitle);

  unsigned long _lastWifiAttempt = 0;
  unsigned long _lastNtpAttempt = 0;
  unsigned long _lastOtaCheck = 0;
  bool _timeSyncStarted = false;
};
