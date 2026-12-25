// Host tests for Gorilla Layers. A small keymap stands in for QMK: keys are
// looked up through the layers on, a key keeps the keycode it had when it went
// down (QMK's layer cache), and an MO() key the module passes on turns its
// layer on and off as QMK's would.

#include <stdio.h>
#include <string.h>

#include "../gorilla_layers.h"

bool process_record_gorilla_layers(uint16_t keycode, keyrecord_t *record);

enum layers { BASE, LOWER, RAISE, EXTEND };
enum keys { K_LOWER, K_RAISE, K_EXTEND, K_CAPS, K_H, K_X, KEY_COUNT };

#define ____ 0  // transparent

// GL_LOCK sits on Caps on Lower and Raise, as Engram has it. Extend's Caps is
// transparent, so Extend+Caps finds the GL_LOCK of a layer beneath. X is a
// GL_LOCK on the base layer, which every layer above reaches through.
static const uint16_t keymap[4][KEY_COUNT] = {
    //             Lower      Raise      Extend      Caps          H     X
    [BASE]   = {MO(LOWER), MO(RAISE), MO(EXTEND), 'C',          'h',  GORILLA_LOCK},
    [LOWER]  = {____,      '0',       ____,       GORILLA_LOCK, '4',  ____},
    [RAISE]  = {____,      ____,      ____,       GORILLA_LOCK, '<',  ____},
    [EXTEND] = {____,      ____,      ____,       ____,         'F',  ____},
};

layer_state_t   layer_state;
static uint16_t cache[KEY_COUNT];
static char     typed[64];

bool layer_state_is(uint8_t layer) { return layer == BASE || (layer_state >> layer & 1); }
void layer_on(uint8_t layer) { layer_state |= 1u << layer; }
void layer_off(uint8_t layer) { layer_state &= ~(1u << layer); }
bool process_record_gorilla_layers_kb(uint16_t keycode, keyrecord_t *record) { return true; }

// The layer shown while the locked layer's key is held, set by each test
static uint8_t held_choice = GL_NO_LAYER;
uint8_t        gorilla_held_layer(uint8_t layer) { return held_choice; }

// The layers GL_LOCK leaves out: Extend, as Engram has it, unless a test says
// otherwise
static layer_state_t excluded;
bool                 is_gorilla_excluded(uint8_t layer) { return excluded >> layer & 1; }

uint8_t get_highest_layer(layer_state_t state) {
    uint8_t layer = 0;
    while (state >>= 1) {
        layer++;
    }
    return layer;
}

// The highest layer on where the key isn't transparent, as QMK's
// layer_switch_get_layer()
static uint8_t key_layer(keypos_t key) {
    for (int layer = EXTEND; layer > BASE; layer--) {
        if (layer_state_is(layer) && keymap[layer][key.col] != ____) {
            return layer;
        }
    }
    return BASE;
}

static void event(int key, bool pressed) {
    const keypos_t pos     = {.col = key, .row = 0};
    const uint16_t keycode = pressed ? (cache[key] = keymap[key_layer(pos)][key]) : cache[key];
    keyrecord_t    record  = {.event = {.key = pos, .pressed = pressed}};
    if (!process_record_gorilla_layers(keycode, &record)) {
        return;
    }
    if (IS_QK_MOMENTARY(keycode)) {
        pressed ? layer_on(QK_MOMENTARY_GET_LAYER(keycode)) : layer_off(QK_MOMENTARY_GET_LAYER(keycode));
    } else if (pressed && keycode < 0x80) {
        strncat(typed, (const char[]){(char)keycode, 0}, sizeof typed - strlen(typed) - 1);
    }
}

static void down(int key) { event(key, true); }
static void up(int key) { event(key, false); }
static void tap(int key) { down(key), up(key); }

// Hold a layer's key, tap Caps, let go: GL_LOCK on Lower and Raise
static void lock(int layer_key) { down(layer_key), tap(K_CAPS), up(layer_key); }

// Extend+Caps: the GL_LOCK of the layer beneath, which unlocks it when it's
// the locked one
static void extend_caps(void) { down(K_EXTEND), tap(K_CAPS), up(K_EXTEND); }

static int failures;

static void check_on(const char *name, int layer, bool want) {
    if (layer_state_is(layer) != want) {
        printf("FAIL %s\n", name);
        failures++;
    } else {
        printf("ok   %s\n", name);
    }
}

static void check(const char *name, const char *want) {
    if (strcmp(typed, want) != 0) {
        printf("FAIL %s: typed \"%s\", want \"%s\"\n", name, typed, want);
        failures++;
    } else {
        printf("ok   %s\n", name);
    }
}

// Start each test with no layer on and the module unlocked
static void reset(void) {
    excluded = 1u << EXTEND;
    if (layer_state & (1u << LOWER | 1u << RAISE)) {
        extend_caps();  // unlock
    }
    layer_state = 0;
    held_choice = GL_NO_LAYER;
    typed[0]    = 0;
}

int main(void) {
    reset();
    lock(K_LOWER), tap(K_H), down(K_LOWER), tap(K_H), up(K_LOWER);
    check("Lower+Caps, H, Lower+H types 4h", "4h");

    tap(K_H);
    check("letting go of the locked key turns the layer back on", "4h4");

    tap(K_CAPS), tap(K_H);
    check("Caps on locked Lower unlocks", "4h4h");

    reset();
    lock(K_RAISE), tap(K_H), down(K_RAISE), tap(K_H), up(K_RAISE);
    check("Raise locks the same way", "<h");

    reset();
    down(K_LOWER), tap(K_CAPS), tap(K_H), up(K_LOWER), tap(K_H);
    check("holding the key that locks keeps the layer on after it", "44");

    reset();
    lock(K_LOWER), down(K_LOWER), tap(K_CAPS), up(K_LOWER), tap(K_H);
    check("holding locked Lower gives Caps its base key, and the lock stays", "C4");

    reset();
    lock(K_RAISE), lock(K_LOWER), tap(K_H);
    check("Lower+Caps on locked Raise unlocks: Caps finds Raise's GL_LOCK", "h");
    check_on("and Lower isn't locked", LOWER, false);

    reset();
    lock(K_LOWER), down(K_LOWER), lock(K_RAISE), up(K_LOWER), tap(K_H);
    check("the lock moves while locked Lower's key is held, and Lower stays off", "<");

    reset();
    down(K_RAISE), extend_caps(), up(K_RAISE), tap(K_H);
    check("Raise+Extend+Caps locks Raise: GL_LOCK passes over excluded Extend", "<");
    check_on("and Extend isn't locked", EXTEND, false);

    reset();
    excluded = 0;
    down(K_RAISE), extend_caps(), up(K_RAISE), tap(K_H);
    check("with nothing excluded, Raise+Extend+Caps locks Extend, the highest layer", "F");
    check_on("and Raise goes off with its key", RAISE, false);
    excluded = 1u << EXTEND;
    down(K_EXTEND), up(K_EXTEND);  // Extend's key, held in reverse, then let go
    tap(K_H);
    check("Extend stays locked through its key", "FF");

    reset();
    lock(K_RAISE), down(K_EXTEND), tap(K_H), up(K_EXTEND), tap(K_H);
    check("Extend on locked Raise gives Extend", "F<");

    reset();
    lock(K_LOWER), extend_caps(), tap(K_H);
    check("Extend+Caps on locked Lower unlocks: Caps finds Lower's GL_LOCK", "h");

    reset();
    extend_caps();
    check("Extend+Caps with nothing locked is Caps's base key", "C");

    reset();
    tap(K_X), tap(K_H);
    check("GL_LOCK with no layer on locks nothing", "h");

    reset();
    down(K_LOWER), tap(K_X), up(K_LOWER), tap(K_H);
    check("GL_LOCK on the base layer, reached from Lower, locks Lower", "4");

    reset();
    lock(K_RAISE), tap(K_X), tap(K_H);
    check("GL_LOCK on the base layer unlocks the locked layer", "h");

    reset();
    lock(K_LOWER), down(K_LOWER), tap(K_X), up(K_LOWER), tap(K_H);
    check("unlocked while the locked key is held: the layer stays off", "h");

    reset();
    lock(K_LOWER), tap(K_RAISE), tap(K_H);
    check("Raise on locked Lower is still 0", "04");

    reset();
    lock(K_LOWER);
    layer_off(LOWER);  // as TO() or layer_clear() would
    tap(K_H), tap(K_LOWER), tap(K_H);
    check("a layer turned off elsewhere is no longer locked", "hh");

    reset();
    held_choice = RAISE;
    lock(K_LOWER), down(K_LOWER), tap(K_H), up(K_LOWER), tap(K_H);
    check("holding locked Lower shows the layer the keymap picks", "<4");
    check_on("letting go turns the picked layer off", RAISE, false);

    reset();
    held_choice = RAISE;
    lock(K_LOWER), down(K_LOWER), tap(K_CAPS), up(K_LOWER), tap(K_H);
    check("Caps on the picked layer locks it, and it stays on", "<");
    check_on("and Lower stays off", LOWER, false);

    reset();
    down(K_LOWER), tap(K_CAPS), tap(K_CAPS), tap(K_H), up(K_LOWER), tap(K_H);
    check("unlocked while the key that locked is held: on until it comes up", "4h");

    reset();
    down(K_LOWER), tap(K_CAPS), extend_caps(), tap(K_H), up(K_LOWER), tap(K_H);
    check("unlocked from another layer while the key that locked is held: the same", "4h");

    reset();
    held_choice = RAISE;
    lock(K_LOWER);
    layer_on(RAISE);  // as TG(RAISE) would
    down(K_LOWER), up(K_LOWER);
    check_on("a picked layer that was already on stays on", RAISE, true);

    printf(failures ? "%d failed\n" : "all passed\n", failures);
    return failures != 0;
}
