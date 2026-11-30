/*
 * ACCENT light: the underglow turns blue while the ACCENT layer is on, and only then
 * (no timer here: the layer itself ends after the next key, or after the sticky layer's
 * release-after-ms), then goes back to what it was before: off (the default on this
 * keyboard), or the Caps Lock light, with the same color and effect.
 *
 * The RGB commands go through the behavior queue, like the Caps Lock macro, so ZMK also
 * sends them to the right half. Runs on the central (left) half only, which sees the
 * layers.
 *
 * Settings: ZMK saves the underglow state 60 s after the last change. The restore puts
 * the state back as it was, so that save finds the same data and writes nothing.
 */

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/kernel.h>

#include <dt-bindings/zmk/rgb.h>
#include <zmk/behavior.h>
#include <zmk/behavior_queue.h>
#include <zmk/event_manager.h>
#include <zmk/events/layer_state_changed.h>
#include <zmk/events/position_state_changed.h>
#include <zmk/keymap.h>
#include <zmk/rgb_underglow.h>

#define ACCENT_LAYER_NODE DT_NODELABEL(accent_layer)
#define RGB_UG_NODE DT_NODELABEL(rgb_ug)

/* Builds whose keymap has no accent_layer node (e.g. settings_reset) get nothing */
#if DT_NODE_EXISTS(ACCENT_LAYER_NODE) && DT_NODE_EXISTS(RGB_UG_NODE)

/* Layer ids follow the order of the layer nodes in the keymap */
#define ACCENT_LAYER ((zmk_keymap_layer_id_t)DT_NODE_CHILD_IDX(ACCENT_LAYER_NODE))

/*
 * Light sky blue, full saturation (RGB 0, 170, 255 at full brightness): 240 (pure blue)
 * looks dark on the LEDs, 180 is cyan. The brightness stays the one of the current color.
 */
#define ACCENT_HUE 200
#define ACCENT_SAT 100
#define EFFECT_SOLID 0

static struct {
    struct zmk_led_hsb color;
    int effect;
    bool on;
} saved;

static bool lit;

/*
 * Press only: the RGB behavior does nothing on release, and each command is one message
 * to the right half, whose queue holds 5 (CONFIG_ZMK_SPLIT_BLE_CENTRAL_SPLIT_RUN_QUEUE_SIZE).
 * Each layer change sends 3 at most.
 */
static void rgb_command(uint32_t command, uint32_t param) {
    const struct zmk_behavior_binding binding = {
        .behavior_dev = DEVICE_DT_NAME(RGB_UG_NODE),
        .param1 = command,
        .param2 = param,
    };
    /* The RGB behavior does not use the position */
    const struct zmk_behavior_binding_event event = {
        .position = 0,
        .timestamp = k_uptime_get(),
#if IS_ENABLED(CONFIG_ZMK_SPLIT)
        .source = ZMK_POSITION_STATE_CHANGE_SOURCE_LOCAL,
#endif
    };

    zmk_behavior_queue_add(&event, binding, true, 0);
}

static int accent_led_listener(const zmk_event_t *eh) {
    const struct zmk_layer_state_changed *ev = as_zmk_layer_state_changed(eh);

    if (ev == NULL || ev->layer != ACCENT_LAYER) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    if (ev->state && !lit) {
        bool on = false;
        zmk_rgb_underglow_get_state(&on);
        saved.on = on;
        saved.color = zmk_rgb_underglow_calc_hue(0);
        saved.effect = zmk_rgb_underglow_calc_effect(0);
        lit = true;

        /* Color first, so the first frame after RGB_ON is already blue */
        rgb_command(RGB_COLOR_HSB_CMD, RGB_COLOR_HSB_VAL(ACCENT_HUE, ACCENT_SAT, saved.color.b));
        if (saved.effect != EFFECT_SOLID) {
            rgb_command(RGB_EFS_CMD, EFFECT_SOLID);
        }
        rgb_command(RGB_ON_CMD, 0);
    } else if (!ev->state && lit) {
        lit = false;

        rgb_command(RGB_COLOR_HSB_CMD,
                    RGB_COLOR_HSB_VAL(saved.color.h, saved.color.s, saved.color.b));
        if (saved.effect != EFFECT_SOLID) {
            rgb_command(RGB_EFS_CMD, saved.effect);
        }
        rgb_command(saved.on ? RGB_ON_CMD : RGB_OFF_CMD, 0);
    }

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(accent_led, accent_led_listener);
ZMK_SUBSCRIPTION(accent_led, zmk_layer_state_changed);

#endif /* DT_NODE_EXISTS(ACCENT_LAYER_NODE) && DT_NODE_EXISTS(RGB_UG_NODE) */
