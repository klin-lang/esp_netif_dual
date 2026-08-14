# esp_netif_dual

Thin **ESP-IDF dual Wi‑Fi + Ethernet** glue for [Klin](https://github.com/klin-lang/klin).

**Does not** bring up Wi‑Fi or ETH — start both with
[`esp_wifi`](https://github.com/klin-lang/esp_wifi) and
[`esp_eth`](https://github.com/klin-lang/esp_eth) (two `esp_netif`s, independent
DHCP). This package only selects the **default route** and exposes route
metrics / a poll-based prefer-ETH failover.

Looks up IDF ifkeys `WIFI_STA_DEF` / `ETH_DEF` (what those packages create).

Klin issue [104](https://github.com/klin-lang/klin/blob/main/issues/104-later-tracks-esp-network.md) **N1** /
[113](https://github.com/klin-lang/klin/blob/main/issues/113-esp-netif-dual-idf.md).

## Status (`@v0.1.0`)

| API | Notes |
|---|---|
| `wifi_present` / `eth_present` | Netif handle exists |
| `wifi_up` / `eth_up` | L2 up |
| `wifi_has_ip` / `eth_has_ip` | Non-zero IPv4 |
| `prefer_wifi` / `prefer_eth` | `esp_netif_set_default_netif` |
| `apply_prefer_eth` | Poll: ETH if IP else Wi‑Fi if IP (no event handlers) |
| `default_is_wifi` / `default_is_eth` | Current default |
| `wifi_route_prio` / `eth_route_prio` | Read metrics |
| `set_wifi_route_prio` / `set_eth_route_prio` | Write metrics (IDF ≥ 5.5; else `ESP_ERR_NOT_SUPPORTED`) |
| `last_choice` | `0` / `1` wifi / `2` eth after prefer/apply |
| `version()` | → `1` |

**Out of scope:** bonding / LACP, SoftAP+ETH, hidden reconnect.

## Requirements

- Klin + ESP-IDF **v5.x** (`esp_netif`)
- Both netifs created by `esp_wifi` STA + `esp_eth` (or equivalent ifkeys)

## Usage

```klin
import "github/klin-lang/esp_netif_dual" dual

@[cexport, codename("klin_app_main")]
fn app() {
  // … wifi.sta_wait_ip … and eth.wait_ip … first …
  let mut e = dual.apply_prefer_eth()
  if e != dual.err_ok() {
    return
  }
  // later in your loop (poll failover — explicit):
  e = dual.apply_prefer_eth()
}
```

```sh
klin get github/klin-lang/esp_netif_dual@v0.1.0
```

## Contract (prime rule)

- No hidden event handlers or background failover task — you call `apply_prefer_eth`.
- No link bring-up — Wi‑Fi/ETH packages own that cost.
- Errors are `i32` (`esp_err_t`).

## Changelog

| Tag | Notes |
|---|---|
| `@v0.1.0` | Prefer ETH / poll failover / route prio — [104] N1 |

## Links

- Network later: https://github.com/klin-lang/klin/blob/main/issues/104-later-tracks-esp-network.md
- Wi‑Fi / ETH: https://github.com/klin-lang/esp_wifi · https://github.com/klin-lang/esp_eth
- Sockets / HTTP: https://github.com/klin-lang/esp_sockets · https://github.com/klin-lang/esp_http
