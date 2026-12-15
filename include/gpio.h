// gpio.h
bool gpioInit();
void timersInit();           // 40s-Fetch-Ticker & 24h-OTA-Ticker starten
bool takeFetchDueFlag();     // liest & resettet 40s-Flag
bool takeOtaDueFlag();       // liest & resettet 24h-Flag
int  readLdrRaw();