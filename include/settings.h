// settings.h
#pragma once
#include "types.h"

bool settingsInit();
void settingsSave(const AppContext& ctx);
void settingsResetDefaults(AppContext& ctx);
