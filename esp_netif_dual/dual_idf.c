/* ESP-IDF dual Wi‑Fi+ETH glue for Klin — explicit prefer / poll failover. */
#include "dual_idf.h"

#include "esp_err.h"
#include "esp_idf_version.h"
#include "esp_netif.h"

static int s_last_choice;

static esp_netif_t *klin_dual_wifi(void)
{
    return esp_netif_get_handle_from_ifkey(KLIN_DUAL_WIFI_IFKEY);
}

static esp_netif_t *klin_dual_eth(void)
{
    return esp_netif_get_handle_from_ifkey(KLIN_DUAL_ETH_IFKEY);
}

static int klin_dual_has_ip(esp_netif_t *n)
{
    esp_netif_ip_info_t ip;

    if (n == NULL) {
        return 0;
    }
    if (esp_netif_get_ip_info(n, &ip) != ESP_OK) {
        return 0;
    }
    return ip.ip.addr != 0 ? 1 : 0;
}

int klin_dual_wifi_present(void)
{
    return klin_dual_wifi() != NULL ? 1 : 0;
}

int klin_dual_eth_present(void)
{
    return klin_dual_eth() != NULL ? 1 : 0;
}

int klin_dual_wifi_up(void)
{
    esp_netif_t *n = klin_dual_wifi();
    return (n != NULL && esp_netif_is_netif_up(n)) ? 1 : 0;
}

int klin_dual_eth_up(void)
{
    esp_netif_t *n = klin_dual_eth();
    return (n != NULL && esp_netif_is_netif_up(n)) ? 1 : 0;
}

int klin_dual_wifi_has_ip(void)
{
    return klin_dual_has_ip(klin_dual_wifi());
}

int klin_dual_eth_has_ip(void)
{
    return klin_dual_has_ip(klin_dual_eth());
}

int klin_dual_prefer_wifi(void)
{
    esp_netif_t *n = klin_dual_wifi();
    if (n == NULL) {
        return (int)ESP_ERR_INVALID_STATE;
    }
    s_last_choice = 1;
    return (int)esp_netif_set_default_netif(n);
}

int klin_dual_prefer_eth(void)
{
    esp_netif_t *n = klin_dual_eth();
    if (n == NULL) {
        return (int)ESP_ERR_INVALID_STATE;
    }
    s_last_choice = 2;
    return (int)esp_netif_set_default_netif(n);
}

int klin_dual_apply_prefer_eth(void)
{
    if (klin_dual_eth_has_ip()) {
        return klin_dual_prefer_eth();
    }
    if (klin_dual_wifi_has_ip()) {
        return klin_dual_prefer_wifi();
    }
    s_last_choice = 0;
    return (int)ESP_ERR_INVALID_STATE;
}

int klin_dual_default_is_wifi(void)
{
    esp_netif_t *d = esp_netif_get_default_netif();
    esp_netif_t *w = klin_dual_wifi();
    return (d != NULL && w != NULL && d == w) ? 1 : 0;
}

int klin_dual_default_is_eth(void)
{
    esp_netif_t *d = esp_netif_get_default_netif();
    esp_netif_t *e = klin_dual_eth();
    return (d != NULL && e != NULL && d == e) ? 1 : 0;
}

int klin_dual_wifi_route_prio(void)
{
    esp_netif_t *n = klin_dual_wifi();
    if (n == NULL) {
        return -1;
    }
    return esp_netif_get_route_prio(n);
}

int klin_dual_eth_route_prio(void)
{
    esp_netif_t *n = klin_dual_eth();
    if (n == NULL) {
        return -1;
    }
    return esp_netif_get_route_prio(n);
}

int klin_dual_set_wifi_route_prio(int prio)
{
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 5, 0)
    esp_netif_t *n = klin_dual_wifi();
    if (n == NULL) {
        return (int)ESP_ERR_INVALID_STATE;
    }
    if (esp_netif_set_route_prio(n, prio) < 0) {
        return (int)ESP_FAIL;
    }
    return (int)ESP_OK;
#else
    (void)prio;
    return (int)ESP_ERR_NOT_SUPPORTED;
#endif
}

int klin_dual_set_eth_route_prio(int prio)
{
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 5, 0)
    esp_netif_t *n = klin_dual_eth();
    if (n == NULL) {
        return (int)ESP_ERR_INVALID_STATE;
    }
    if (esp_netif_set_route_prio(n, prio) < 0) {
        return (int)ESP_FAIL;
    }
    return (int)ESP_OK;
#else
    (void)prio;
    return (int)ESP_ERR_NOT_SUPPORTED;
#endif
}

int klin_dual_last_choice(void)
{
    return s_last_choice;
}
