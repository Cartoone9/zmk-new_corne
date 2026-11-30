/*
 * Automatic OS mode: the MAC layer follows the active Bluetooth profile.
 *
 * Profiles in MAC_PROFILES turn the MAC layer on; every other profile turns it off.
 * ZMK raises zmk_ble_active_profile_changed when a profile is selected and each time
 * the active profile connects, so the mode comes back after deep sleep too.
 * The PC/Mac keys on the BOARD layer still work as a manual override until the next event.
 *
 * Assumes the keyboard is used over Bluetooth only (over USB the mode still follows
 * the Bluetooth profile).
 */

#include <zephyr/devicetree.h>
#include <zephyr/sys/util.h>

#include <zmk/event_manager.h>
#include <zmk/events/ble_active_profile_changed.h>
#include <zmk/keymap.h>

#define MAC_LAYER_NODE DT_NODELABEL(mac_layer)

/* Builds whose keymap has no mac_layer node (e.g. settings_reset) get nothing */
#if DT_NODE_EXISTS(MAC_LAYER_NODE)

/* BT_SEL 1 ("BT 2" on the BOARD layer) is the Mac; BT 1 (PC) and BT 3 (Linux) stay in PC mode.
 * Add more with BIT(n) | BIT(m). */
#define MAC_PROFILES BIT(1)

/* Layer ids follow the order of the layer nodes in the keymap */
#define MAC_LAYER ((zmk_keymap_layer_id_t)DT_NODE_CHILD_IDX(MAC_LAYER_NODE))

static int os_mode_listener(const zmk_event_t *eh) {
    const struct zmk_ble_active_profile_changed *ev = as_zmk_ble_active_profile_changed(eh);

    if (ev == NULL) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    if (MAC_PROFILES & BIT(ev->index)) {
        zmk_keymap_layer_activate(MAC_LAYER);
    } else {
        zmk_keymap_layer_deactivate(MAC_LAYER);
    }

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(os_mode, os_mode_listener);
ZMK_SUBSCRIPTION(os_mode, zmk_ble_active_profile_changed);

#endif /* DT_NODE_EXISTS(MAC_LAYER_NODE) */
