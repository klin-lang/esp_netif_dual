#pragma once
#include <stdint.h>
int klin_dual_wifi_present(void);
int klin_dual_eth_present(void);
int klin_dual_wifi_up(void);
int klin_dual_eth_up(void);
int klin_dual_wifi_has_ip(void);
int klin_dual_eth_has_ip(void);
int klin_dual_prefer_wifi(void);
int klin_dual_prefer_eth(void);
int klin_dual_apply_prefer_eth(void);
int klin_dual_default_is_wifi(void);
int klin_dual_default_is_eth(void);
int klin_dual_wifi_route_prio(void);
int klin_dual_eth_route_prio(void);
int klin_dual_set_wifi_route_prio(int prio);
int klin_dual_set_eth_route_prio(int prio);
int klin_dual_last_choice(void);
