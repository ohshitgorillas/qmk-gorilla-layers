// Gorilla Layers: lock a layer on as QMK's Layer Lock does, and its key flips
// it off while held. See README.md.
#pragma once

#include "quantum.h"

// No layer, for gorilla_held_layer()
#define GL_NO_LAYER 0xFF

// Whether GL_LOCK leaves a layer out. The default is false: every layer can be
// locked. Define it in your keymap to exclude layers; GL_LOCK then passes over
// them and acts on the highest layer on beneath them.
bool is_gorilla_excluded(uint8_t layer);

// The layer to turn on while the locked layer's key is held, given the locked
// layer. The default is GL_NO_LAYER: the locked layer goes off and nothing
// else comes on, so the layers beneath show. Define it in your keymap to choose.
uint8_t gorilla_held_layer(uint8_t layer);
