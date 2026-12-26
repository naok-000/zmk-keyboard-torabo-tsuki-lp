// SPDX-License-Identifier: MIT

#define DT_DRV_COMPAT naok_ble_profile_layer

#include <zephyr/devicetree.h>
#include <zephyr/sys/util_macro.h>

#if IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL) && DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

#include <zephyr/settings/settings.h>
#include <zephyr/sys/util.h>
#include <zmk/ble.h>
#include <zmk/event_manager.h>
#include <zmk/events/ble_active_profile_changed.h>
#include <zmk/keymap.h>

static const uint8_t profiles[] = DT_INST_PROP(0, ble_profiles);

static int update_layer(void) {
    for (size_t i = 0; i < ARRAY_SIZE(profiles); i++) {
        if (profiles[i] == zmk_ble_active_profile_index()) {
            return zmk_keymap_layer_activate(DT_INST_PROP(0, layer));
        }
    }
    return zmk_keymap_layer_deactivate(DT_INST_PROP(0, layer));
}

static int ble_profile_layer_listener(const zmk_event_t *eh) {
    update_layer();
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(ble_profile_layer, ble_profile_layer_listener);
ZMK_SUBSCRIPTION(ble_profile_layer, zmk_ble_active_profile_changed);

// 起動時に保存済みのプロファイルが読み込まれても、イベントは発行されない
SETTINGS_STATIC_HANDLER_DEFINE(ble_profile_layer, "ble_profile_layer", NULL, NULL, update_layer, NULL);

#endif
