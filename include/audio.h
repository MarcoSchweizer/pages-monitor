// audio.h
bool audioInit();
void audioCheckAlarm(const AppContext& ctx); // prüft nächste Abfahrt <= alertOffset
void audioSnooze();
void audioUpdate();                          // non-blocking Piezo-Takt