// ui_controller.cpp (Skizze)
// handleUiInput():
//   if (ctx.page == MAIN_BOARD):
//     SHORT  -> if buzzerActive: snoozeBuzzer(); displayPower(true);
//     DOUBLE -> ctx.alertOn = !ctx.alertOn;
//     LONG_3S-> ctx.page = SETTINGS_MENU; ctx.cursor = MENU_EXIT;
//
//   if (ctx.page == SETTINGS_MENU):
//     SHORT  -> cursor++ (scroll down mit wrap-around)
//     DOUBLE -> if EXIT: ctx.page = MAIN_BOARD; else: ctx.page = PARAM_EDIT;
//     LONG_3S-> ctx.page = MAIN_BOARD;
//
//   if (ctx.page == PARAM_EDIT):
//     SHORT  -> Wert erhöhen (brightFactor +0.10 oder alertOffset +5, mit overflow -> 0)
//     DOUBLE -> ctx.page = SETTINGS_MENU;
//     LONG_3S-> ctx.page = MAIN_BOARD;
// uiIsBusy(ctx):
//   - Falls ctx.page != MAIN_BOARD:
//       - Prüfe Inaktivitäts-Timeout (z. B. > 30s ohne Tastendruck -> ctx.page = MAIN_BOARD)
//       - Wenn noch im Menü -> return true (BLOCKIERT OTA, EFA & Sleep)
//   - Falls Taster gerade gehalten wird (z. B. auf dem Weg zu 3s Long-Press):
//       - return true (BLOCKIERT OTA & EFA, damit Long-Press nicht abgewürgt wird)
//   - Sonst -> return false