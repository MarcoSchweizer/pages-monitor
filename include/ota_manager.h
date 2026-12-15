// ota_manager.h
#pragma once

bool otaInit();
bool otaCheckAvailable();   // true = Update verfügbar (GitLab-Registry)
void otaPerformUpdate();    // flasht & rebootet; kehrt bei Fehler zurück
const char* otaLastError();
