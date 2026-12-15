// display_manager.h
bool displayInit();
void displaySetPower(bool on);
void displayApplyBrightness(int ldrRaw, float factor);
void displayRenderActivePage(const AppContext& ctx); // wählt Main-Board oder Settings-Menü
void displayShowError(error_code error);