#pragma once
#include <Arduino.h>

// Minimaler OTA-Client für die GitLab Generic Package Registry.
// Prüft die Remote-Version (Semver) und aktualisiert die Firmware bei
// Bedarf per ESP8266HTTPUpdate (Reboot bei Erfolg). Bewusst ohne
// Display-/EFA-Abhängigkeit, damit der Mechanismus isoliert testbar ist.

class OtaManager {
public:
  // WLAN verbinden (blockierend bis Timeout). Liefert false ohne Verbindung.
  bool connectWifi(unsigned long timeoutMs = 15000);

  bool isConnected() const;

  // Einmaliger Check: Remote-Version laden, vergleichen und ggf. updaten.
  // Kein Update nötig -> false, kein Nebenwirkung. Update gestartet -> true
  // (bei Erfolg rebootet das Board, bei Fehlschlag kehrt die Methode zurück).
  bool checkAndApply();

  const String& lastError() const { return _lastError; }

private:
  String fetchRemoteVersion();

  static bool remoteVersionIsNewer(const String& remote, const String& current);

  unsigned long _lastErrorAt = 0;
  String _lastError;
};
