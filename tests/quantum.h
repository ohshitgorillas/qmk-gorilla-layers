// The parts of QMK the module uses, for the host tests. The layer functions
// are in test_gorilla_layers.c.
#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint8_t col;
    uint8_t row;
} keypos_t;

typedef struct {
    struct {
        keypos_t key;
        bool     pressed;
    } event;
} keyrecord_t;

#define ASSERT_COMMUNITY_MODULES_MIN_API_VERSION(major, minor, patch)

#define QK_MOMENTARY              0x5220
#define QK_MOMENTARY_MAX          0x523F
#define MO(layer)                 (QK_MOMENTARY | ((layer) & 0x1F))
#define IS_QK_MOMENTARY(code)     ((code) >= QK_MOMENTARY && (code) <= QK_MOMENTARY_MAX)
#define QK_MOMENTARY_GET_LAYER(k) ((k) & 0x1F)

#define GORILLA_LOCK 0x7E00

typedef uint32_t layer_state_t;

extern layer_state_t layer_state;
uint8_t              get_highest_layer(layer_state_t state);
bool                 layer_state_is(uint8_t layer);
void layer_on(uint8_t layer);
void layer_off(uint8_t layer);
bool process_record_gorilla_layers_kb(uint16_t keycode, keyrecord_t *record);
