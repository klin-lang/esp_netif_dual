#include "dual_idf.h"

static int s_choice = 2;

int klin_dual_wifi_present(void) { return 1; }
int klin_dual_eth_present(void) { return 1; }
int klin_dual_wifi_up(void) { return 1; }
int klin_dual_eth_up(void) { return 1; }
int klin_dual_wifi_has_ip(void) { return 1; }
int klin_dual_eth_has_ip(void) { return 1; }
int klin_dual_prefer_wifi(void) { s_choice = 1; return 0; }
int klin_dual_prefer_eth(void) { s_choice = 2; return 0; }
int klin_dual_apply_prefer_eth(void) { s_choice = 2; return 0; }
int klin_dual_default_is_wifi(void) { return s_choice == 1 ? 1 : 0; }
int klin_dual_default_is_eth(void) { return s_choice == 2 ? 1 : 0; }
int klin_dual_wifi_route_prio(void) { return 10; }
int klin_dual_eth_route_prio(void) { return 50; }
int klin_dual_set_wifi_route_prio(int prio) { (void)prio; return 0; }
int klin_dual_set_eth_route_prio(int prio) { (void)prio; return 0; }
int klin_dual_last_choice(void) { return s_choice; }
