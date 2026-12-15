// sleep_manager.h
bool sleepShouldEnter(const AppContext& ctx); // 21:00–06:00 Uhr && >5 min inaktiv
void sleepEnterLightSleep();                  // schläft bis Button-ISR oder 06:00 Uhr