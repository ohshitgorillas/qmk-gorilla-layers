# QMK Gorilla Layers

A layer lock for QMK that works like QMK's own, with one twist: while a layer is locked, holding its key takes you back to the base layer.

- **Lock:** hold a layer and tap `GL_LOCK`. The layer stays on when you let go.
- **Peek at the base layer:** hold the locked layer's key. The base layer is back until you let go.
- **No idle timeout:** Gorilla Lock stays on until you unlock it.
- **Unlock:** tap `GL_LOCK` again.

For example, say Lower has 4 under H. Hold Lower, tap `GL_LOCK` and let go: Lower is locked, and H types "4". Hold Lower again and H types "h". Let go, and H types "4" again.

## Keycode

| Key | Alias | Does |
| --- | --- | --- |
| `GORILLA_LOCK` | `GL_LOCK` | Lock or unlock the highest active layer |

Like QMK's `QK_LLCK`, `GL_LOCK` locks the highest active layer, or unlocks it if it's the locked one. Put it on each layer you want to lock, or on the base layer under transparent keys.

## Specific behaviors

While a layer is locked:
- Its `MO()` key works in reverse: press it and the layer turns off, let go and the layer comes back.
- If you unlock while holding that key, the layer stays off when you let go.
- If something else turns the layer off, such as a `TO()` key, the lock ends.

`GL_LOCK` locks a layer however it was turned on, but only `MO()` keys work in reverse. A layer held with `LT()` or `TT()` turns off when you let go of its key, and the lock ends with it.

## Excluding layers

By default `GL_LOCK` can lock any layer. To leave some out, define `is_gorilla_excluded()` in your keymap. `GL_LOCK` passes over an excluded layer and acts on the highest active layer beneath it:

```c
#include "gorilla_layers.h"

bool is_gorilla_excluded(uint8_t layer) {
    return layer == EXTEND;
}
```

With Extend excluded, holding Raise and Extend and tapping `GL_LOCK` locks Raise.

## Peeking at another layer

To show a layer of your choice while the locked layer's key is held, define `gorilla_held_layer()`. It gets the locked layer and returns the layer to show, or `GL_NO_LAYER` for the default:

```c
#include "gorilla_layers.h"

uint8_t gorilla_held_layer(uint8_t layer) {
    return layer == LOWER ? RAISE : GL_NO_LAYER;
}
```

## Installation

Add the module to your userspace, from its root:

```bash
git submodule add https://github.com/ohshitgorillas/qmk-gorilla-layers.git modules/ohshitgorillas/gorilla_layers
```

Then list it in your keymap's `keymap.json`:

```json
{
    "modules": ["ohshitgorillas/gorilla_layers"]
}
```

List it after any module that needs to see layer keys. Gorilla Layers takes some layer key presses and releases for itself, and a module listed after it never sees them. For example, [dave-thompson/switcher](https://github.com/dave-thompson/qmk-modules) closes the app switcher on any key except its own, layer keys included, so list it first. Then, with the switcher's layer locked, tapping that layer's key closes the switcher.
