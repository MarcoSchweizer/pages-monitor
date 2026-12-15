// ui_controller.h
btn_gesture pollButtonGesture();                 // wertet ISR-Flag + Haltezeit aus
void handleUiInput(btn_gesture g, AppContext& ctx); // deine Tabelle: SHORT / DOUBLE / LONG
bool uiIsBusy(const AppContext& ctx);