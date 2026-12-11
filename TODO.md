# TODO

## Nach dem Merge von feature/ota-test nach main (Stand: dev)

### Erledigt (im Repository)
- [x] CI: `main` baut nicht mehr die Display-Demo, sondern die volle Firmware.
      `dev` und `main` bauen + veröffentlichen jeweils ihren Kanal:
      main = `esp8266-firmware`, dev = `esp8266-firmware-dev`.
- [x] Manuelle `publish_ota`-Regel für `feature/ota-test` entfernt,
      `feature/ota-test` nicht mehr in der CI.
- [x] `platformio.ini` aufgeräumt: PoC-Envs entfernt, gemeinsame Basis
      `[env]` ergänzt, nur noch `firmware` und `firmware_dev`.
- [x] PoC-Testprogramme aus `src/` entfernt (Blieben nur als Beweis der
      Machbarkeit; die Firmware enthält alle Komponenten).

### Noch offen – manuell in der GitLab-UI
- [ ] **CI/CD-Variablen wieder auf „Protected“ stellen** (Settings → CI/CD →
      Variables: `DEPLOY_TOKEN`, `DEPLOY_USER`, `WIFI_PASSWORD`, `WIFI_SSID`).
      Grund: Geschützte Variablen laufen nur auf geschützten Branches
      (dann nur noch `main`/`dev`).
- [x] **Alten Deploy-Token `esp32-ota` (gitlab+deploy-token-3812) revoke'n**
      (Settings → Repository → Deploy tokens), da ersetzt durch
      `esp8266-ota` (3895).
- [x] `dev` (und ggf. `main`) als geschützte Branches markieren, damit die
      „Protected“-Variablen dort verfügbar sind.
