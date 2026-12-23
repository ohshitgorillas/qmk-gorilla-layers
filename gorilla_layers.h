// Gorilla Layers: lock a layer on as QMK's Layer Lock does, and its key flips
// it off while held. See README.md.
#pragma once

#include "quantum.h"

// No layer, for gorilla_held_layer()
#define GL_NO_LAYER 0xFF

// The layers GL_LOCK can lock. The default is every layer. Define it in your
// keymap to choose; GL_LOCK tapped while a layer it turns down is the highest
// on unlocks instead.
bool is_gorilla_lockable(uint8_t layer);

// The layer to turn on while the locked layer's key is held, given the locked
// layer. The default is GL_NO_LAYER: the locked layer goes off and nothing
// else comes on, so the layers beneath show. Define it in your keymap to choose.
uint8_t gorilla_held_layer(uint8_t layer);
