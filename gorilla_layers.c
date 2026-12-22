/* Gorilla Layers: lock a layer on with GL_LOCK and the next MO() key.
 *
 * Tap GL_LOCK, then tap a layer's MO() key: the layer stays on. While it is
 * locked its key works the other way round: hold it and the layer goes off,
 * showing the layers beneath, until you let go. Tap GL_LOCK again to unlock.
 */

#include "gorilla_layers.h"

ASSERT_COMMUNITY_MODULES_MIN_API_VERSION(1, 0, 0);

#define NO_LAYER 0xFF

static bool    armed  = false;     // GL_LOCK tapped: the next lockable MO() key locks
static uint8_t locked = NO_LAYER;  // the locked layer
static uint8_t taken  = NO_LAYER;  // an MO() key down whose release is this module's

// Every layer can be locked unless the keymap says otherwise
__attribute__((weak)) bool is_gorilla_lockable(uint8_t layer) {
    return true;
}

static void unlock(void) {
    layer_off(locked);
    locked = NO_LAYER;
}

bool process_record_gorilla_layers(uint16_t keycode, keyrecord_t *record) {
    if (!process_record_gorilla_layers_kb(keycode, record)) {
        return false;
    }

    const bool pressed = record->event.pressed;

    // something else turned the locked layer off (TO(), layer_clear()): the
    // lock is gone. While its key is held the layer is off on purpose.
    if (locked != NO_LAYER && taken != locked && !layer_state_is(locked)) {
        locked = NO_LAYER;
    }

    if (keycode == GORILLA_LOCK) {
        if (pressed) {
            if (locked != NO_LAYER) {
                unlock();
            } else {
                armed = !armed;  // a second tap takes the lock back
            }
        }
        return false;
    }

    if (IS_QK_MOMENTARY(keycode)) {
        const uint8_t layer = QK_MOMENTARY_GET_LAYER(keycode);
        if (pressed) {
            if (layer == locked) {
                // the locked layer's key: off while held
                layer_off(layer);
                taken = layer;
                return false;
            }
            if (armed && is_gorilla_lockable(layer)) {
                armed  = false;
                locked = layer;
                layer_on(layer);
                taken = layer;  // its release must not turn the layer off
                return false;
            }
            // another layer key, such as the one held to reach GL_LOCK: the
            // lock keeps waiting
            return true;
        }
        if (layer == taken) {
            taken = NO_LAYER;
            if (layer == locked) {
                layer_on(layer);
            }
            // unlocked while the key was down: the layer stays off
            return false;
        }
        return true;
    }

    // any other key cancels a waiting lock and does what it does
    if (pressed) {
        armed = false;
    }
    return true;
}
