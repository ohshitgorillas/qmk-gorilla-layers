// Host tests for Gorilla Layers. A small keymap stands in for QMK: keys are
// looked up through the layers on, a key keeps the keycode it had when it went
// down (QMK's layer cache), and an MO() key the module passes on turns its
// layer on and off as QMK's would.

#include <stdio.h>
#include <string.h>

#include "../gorilla_layers.h"

bool process_record_gorilla_layers(uint16_t keycode, keyrecord_t *record);

enum layers { BASE, LOWER, RAISE, EXTEND };
enum keys { K_LOWER, K_RAISE, K_EXTEND, K_B, K_H, K_X, KEY_COUNT };

#define ____ 0  // transparent

static const uint16_t keymap[4][KEY_COUNT] = {
    //             Lower      Raise      Extend      B             H     X
    [BASE]   = {MO(LOWER), MO(RAISE), MO(EXTEND), 'b',          'h',  'x'},
    [LOWER]  = {____,      '0',       ____,       ____,         '4',  ____},
    [RAISE]  = {____,      ____,      ____,       ____,         '<',  ____},
    [EXTEND] = {____,      ____,      ____,       GORILLA_LOCK, ____, ____},
};

static uint32_t layers;
static uint16_t cache[KEY_COUNT];
static char     typed[64];

bool layer_state_is(uint8_t layer) { return layer == BASE || (layers >> layer & 1); }
void layer_on(uint8_t layer) { layers |= 1u << layer; }
void layer_off(uint8_t layer) { layers &= ~(1u << layer); }
bool process_record_gorilla_layers_kb(uint16_t keycode, keyrecord_t *record) { return true; }

// The layers GL_LOCK can lock, as Engram has them
bool is_gorilla_lockable(uint8_t layer) { return layer == LOWER || layer == RAISE; }

// The layer shown while the locked layer's key is held, set by each test
static uint8_t held_choice = GL_NO_LAYER;
uint8_t        gorilla_held_layer(uint8_t layer) { return held_choice; }

static uint16_t resolve(int key) {
    for (int layer = EXTEND; layer > BASE; layer--) {
        if (layer_state_is(layer) && keymap[layer][key] != ____) {
            return keymap[layer][key];
        }
    }
    return keymap[BASE][key];
}

static void event(int key, bool pressed) {
    const uint16_t keycode = pressed ? (cache[key] = resolve(key)) : cache[key];
    keyrecord_t    record  = {.event = {.pressed = pressed}};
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

// Extend+B: hold Extend, tap B, let go of Extend
static void extend_b(void) { down(K_EXTEND), tap(K_B), up(K_EXTEND); }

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

// Start each test with no layer on and the module unlocked, unarmed
static void reset(void) {
    if (layers & (1u << LOWER | 1u << RAISE)) {
        extend_b();  // unlock
    }
    layers      = 0;
    held_choice = GL_NO_LAYER;
    typed[0]    = 0;
    tap(K_X);  // cancels a waiting lock
    typed[0] = 0;
}

int main(void) {
    reset();
    extend_b(), tap(K_LOWER), tap(K_H), down(K_LOWER), tap(K_H), up(K_LOWER);
    check("Extend+B, Lower, H, Lower+H types 4h", "4h");

    tap(K_H);
    check("letting go of the locked key turns the layer back on", "4h4");

    extend_b(), tap(K_H);
    check("Extend+B again unlocks", "4h4h");

    reset();
    extend_b(), tap(K_RAISE), tap(K_H), down(K_RAISE), tap(K_H), up(K_RAISE);
    check("Raise locks the same way", "<h");

    reset();
    extend_b(), tap(K_EXTEND), tap(K_LOWER), tap(K_H);
    check("Extend, not lockable, is passed over while the lock waits", "4");

    reset();
    extend_b(), tap(K_X), tap(K_LOWER), tap(K_H);
    check("any other key cancels the waiting lock and types", "xh");

    reset();
    extend_b(), extend_b(), tap(K_LOWER), tap(K_H);
    check("a second Extend+B takes back the waiting lock", "h");

    reset();
    extend_b(), down(K_LOWER), tap(K_H), up(K_LOWER), tap(K_H);
    check("holding the key that locks keeps the layer on after it", "44");

    reset();
    extend_b(), tap(K_LOWER), down(K_LOWER), extend_b(), up(K_LOWER), tap(K_H);
    check("unlocked while the locked key is held: the layer stays off", "h");

    reset();
    extend_b(), tap(K_LOWER), tap(K_RAISE), tap(K_H);
    check("Raise on locked Lower is still 0", "04");

    reset();
    extend_b(), tap(K_LOWER);
    layer_off(LOWER);  // as TO() or layer_clear() would
    tap(K_H), tap(K_LOWER), tap(K_H);
    check("a layer turned off elsewhere is no longer locked", "hh");

    reset();
    held_choice = RAISE;
    extend_b(), tap(K_LOWER), down(K_LOWER), tap(K_H), up(K_LOWER), tap(K_H);
    check("holding locked Lower shows the layer the keymap picks", "<4");
    check_on("letting go turns the picked layer off", RAISE, false);

    reset();
    held_choice = RAISE;
    extend_b(), tap(K_LOWER);
    layer_on(RAISE);  // as TG(RAISE) would
    down(K_LOWER), up(K_LOWER);
    check_on("a picked layer that was already on stays on", RAISE, true);

    printf(failures ? "%d failed\n" : "all passed\n", failures);
    return failures != 0;
}
