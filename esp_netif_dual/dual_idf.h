/* Thin ESP-IDF dual Wi‑Fi+ETH helpers for Klin.
 * Does not bring up Wi‑Fi/ETH — use esp_wifi + esp_eth first (two netifs).
 * Looks up default ifkeys WIFI_STA_DEF / ETH_DEF. Prefer / failover is explicit
 * (no hidden event handlers). Track [104] N1 / issue 113.
 */
#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define KLIN_DUAL_WIFI_IFKEY "WIFI_STA_DEF"
#define KLIN_DUAL_ETH_IFKEY  "ETH_DEF"

/** 1 if netif handle exists, else 0. */
int klin_dual_wifi_present(void);
int klin_dual_eth_present(void);

/** 1 if netif is up (L2), else 0. */
int klin_dual_wifi_up(void);
int klin_dual_eth_up(void);

/** 1 if IPv4 address non-zero, else 0. */
int klin_dual_wifi_has_ip(void);
int klin_dual_eth_has_ip(void);

/** Force default route to STA / ETH (`esp_netif_set_default_netif`). Returns esp_err_t. */
int klin_dual_prefer_wifi(void);
int klin_dual_prefer_eth(void);

/**
 * Poll-based prefer-ETH: if ETH has IP → prefer ETH; else if Wi‑Fi has IP → prefer Wi‑Fi;
 * else ESP_ERR_INVALID_STATE. No event handlers — call from your loop.
 */
int klin_dual_apply_prefer_eth(void);

/** 1 if current default netif is WIFI_STA_DEF / ETH_DEF. */
int klin_dual_default_is_wifi(void);
int klin_dual_default_is_eth(void);

/** Route metric (`esp_netif_get_route_prio`); −1 if missing. */
int klin_dual_wifi_route_prio(void);
int klin_dual_eth_route_prio(void);

/**
 * Set route metric. Needs IDF ≥ 5.5 (`esp_netif_set_route_prio`);
 * older IDF → ESP_ERR_NOT_SUPPORTED.
 */
int klin_dual_set_wifi_route_prio(int prio);
int klin_dual_set_eth_route_prio(int prio);

/** After `apply_prefer_eth`: 0=none, 1=wifi, 2=eth. */
int klin_dual_last_choice(void);

#ifdef __cplusplus
}
#endif
