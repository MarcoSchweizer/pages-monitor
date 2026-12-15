// settings.h
#pragma once
#include "types.h"

bool settingsInit();                        // Stub: Defaults (später EEPROM-Load)
void settingsSave(const AppContext& ctx);   // Stub: no-op (später EEPROM-Save)
