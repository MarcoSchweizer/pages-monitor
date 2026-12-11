# TODO

## OTA-Test (feature/ota-test) – nach erfolgreichem Merge nach `main`

- [ ] **CI/CD-Variablen wieder auf „Protected“ stellen** (Settings → CI/CD → Variables:
  `DEPLOY_TOKEN`, `DEPLOY_USER`, `WIFI_PASSWORD`, `WIFI_SSID`).
  Grund: Geschützte Variablen laufen nur auf geschützten Branches (dann nur noch `main`).
  Vorher den Publish-Weg über Feature-Branches entfernen:
- [ ] **`.gitlab-ci.yml`: manuelle `publish_ota`-Regel für `feature/ota-test` entfernen**
  (Publish wieder main-only).
- [ ] **Alten Deploy-Token `esp32-ota` (gitlab+deploy-token-3812) revoke'n**
  (Settings → Repository → Deploy tokens), da ersetzt durch `esp8266-ota` (3895).
