# Prefer ETH example (ESP32-S3)

Bring up **both** Wi‑Fi STA (`esp_wifi`) and ETH (`esp_eth`) until each has an
IP, then use this sketch to set the default route (poll `apply_prefer_eth`).

```sh
. $IDF_PATH/export.sh
make emit KLIN=/path/to/klin/bin/klin.dart
make build && make flash
```

Wire your own `klin_app_main` that starts Wi‑Fi + ETH before calling into
`dual.apply_prefer_eth`, or extend this sketch.
