// Gorilla Layers: lock a layer on, and its key flips back to the base layer
// while held. See README.md.
#pragma once

#include "quantum.h"

// The layers GL_LOCK can lock. The default is every layer. Define it in your
// keymap to choose; an MO() key for a layer it turns down is passed over while
// the lock waits, so the layer key held to reach GL_LOCK can be left out.
bool is_gorilla_lockable(uint8_t layer);
