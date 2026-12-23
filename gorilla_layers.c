/* Gorilla Layers: lock a layer on as QMK's Layer Lock does, and its key flips
 * it off while held.
 *
 * Hold a layer and tap GL_LOCK: the layer stays on. While it is locked its MO()
 * key works the other way round: hold it and the layer goes off, showing the
 * layers beneath or the one the keymap picks, until you let go. Tap GL_LOCK
 * again to unlock.
 */

#include "gorilla_layers.h"

ASSERT_COMMUNITY_MODULES_MIN_API_VERSION(1, 0, 0);

#define BIT(layer) ((layer_state_t)1 << (layer))

static uint8_t       locked   = GL_NO_LAYER;  // the locked layer
static uint8_t       reversed = GL_NO_LAYER;  // a locked layer whose key is held, so it is off on purpose
static uint8_t       shown    = GL_NO_LAYER;  // the layer turned on while that key is held
static layer_state_t held     = 0;            // the layers whose MO() key is down
static layer_state_t kept     = 0;            // the MO() keys whose release is this module's

// Every layer can be locked unless the keymap excludes it
__attribute__((weak)) bool is_gorilla_excluded(uint8_t layer) {
    return false;
}

// No layer is turned on while the locked layer's key is held, unless the
// keymap says otherwise
__attribute__((weak)) uint8_t gorilla_held_layer(uint8_t layer) {
    return GL_NO_LAYER;
}

static void unlock(void) {
    if (locked == reversed) {
        // its key is held in reverse: the layer is already off, and stays off
        // when the key comes up
    } else if (held & BIT(locked)) {
        // the key held to lock it is still down: the layer stays on until it
        // comes up, as any MO() key's would
        kept &= ~BIT(locked);
    } else {
        layer_off(locked);
    }
    locked = GL_NO_LAYER;
}

// The highest layer on that the keymap doesn't exclude, or GL_NO_LAYER
static uint8_t highest_lockable(void) {
    layer_state_t on = layer_state;
    while (on) {
        const uint8_t layer = get_highest_layer(on);
        if (!is_gorilla_excluded(layer)) {
            return layer;
        }
        on &= ~BIT(layer);
    }
    return GL_NO_LAYER;
}

// GL_LOCK locks the highest layer on, as QMK's Layer Lock does, passing over
// the layers the keymap excludes, and moves the lock off any other layer. When
// that layer is the locked one, or there is none, it unlocks.
static void gorilla_lock(void) {
    const uint8_t layer = highest_lockable();
    if (layer != GL_NO_LAYER && layer != locked) {
        if (locked != GL_NO_LAYER) {
            unlock();
        }
        locked = layer;
        if (layer == shown) {
            shown = GL_NO_LAYER;  // locked now, so it stays on when the key showing it comes up
        }
        if (held & BIT(layer)) {
            kept |= BIT(layer);  // the key held to reach GL_LOCK: its release must not turn the layer off
        }
    } else if (locked != GL_NO_LAYER) {
        unlock();
    }
}

static bool process_momentary(uint8_t layer, bool pressed) {
    if (pressed) {
        held |= BIT(layer);
        if (layer != locked) {
            return true;
        }
        // the locked layer's key: off while held, and the keymap's choice on,
        // unless something else already turned it on
        layer_off(layer);
        const uint8_t pick = gorilla_held_layer(layer);
        if (pick != GL_NO_LAYER && !layer_state_is(pick)) {
            layer_on(pick);
            shown = pick;
        }
        reversed = layer;
        kept |= BIT(layer);
        return false;
    }

    held &= ~BIT(layer);
    if (!(kept & BIT(layer))) {
        return true;
    }
    kept &= ~BIT(layer);
    if (layer == reversed) {
        reversed = GL_NO_LAYER;
        if (shown != GL_NO_LAYER) {
            layer_off(shown);
            shown = GL_NO_LAYER;
        }
    }
    if (layer == locked) {
        layer_on(layer);
    }
    // unlocked while the key was down: the layer stays off
    return false;
}

bool process_record_gorilla_layers(uint16_t keycode, keyrecord_t *record) {
    if (!process_record_gorilla_layers_kb(keycode, record)) {
        return false;
    }

    // something else turned the locked layer off (TO(), layer_clear()): the
    // lock is gone. While its key is held the layer is off on purpose.
    if (locked != GL_NO_LAYER && locked != reversed && !(layer_state & BIT(locked))) {
        locked = GL_NO_LAYER;
    }

    if (keycode == GORILLA_LOCK) {
        if (record->event.pressed) {
            gorilla_lock();
        }
        return false;
    }

    if (IS_QK_MOMENTARY(keycode)) {
        return process_momentary(QK_MOMENTARY_GET_LAYER(keycode), record->event.pressed);
    }
    return true;
}
