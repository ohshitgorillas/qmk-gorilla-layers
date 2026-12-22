# QMK Gorilla Layers

Lock a layer on in QMK, and its key flips back to the base layer, or a layer you pick, while you hold it.

- **Tap `GL_LOCK`, then tap a layer's key** (an `MO()` key) and the layer stays on.
- **Hold the locked layer's key** and the layer goes off until you let go, showing the base layer, or a layer you pick, for as long as you hold it.
- **Tap `GL_LOCK` again** to unlock.

Say Lower has the number row on your home row, with 4 on H. Tap `GL_LOCK` and then Lower, and H types 4 until you unlock. Hold Lower while Lower is locked, and H types h. So `GL_LOCK`, Lower, H, Lower+H types `4h`.

## Differences from QMK's Layer Lock

QMK's own [Layer Lock](https://docs.qmk.fm/features/layer_lock) (`QK_LLCK`) locks the layer you are holding when you tap it, and tapping the layer's key unlocks it.

- **The layer key is reversed, not a way out.** Holding a locked layer's key gives you the base layer back for a moment; only `GL_LOCK` unlocks.
- **`GL_LOCK` comes first, the layer second.** So `GL_LOCK` can sit on a layer of its own and still lock any other.
- **One layer is locked at a time.**

## Keycodes

| Key | Alias | Does |
| --- | --- | --- |
| `GORILLA_LOCK` | `GL_LOCK` | Unlocks the locked layer, or waits for the next layer key to lock |

## Locking

After `GL_LOCK`, the lock waits:

- **A tap of a lockable layer's `MO()` key** locks that layer. The key's tap does nothing else, and holding it longer changes nothing.
- **A layer key the keymap doesn't let it lock** is passed over and works as usual, and the lock keeps waiting. Releases of every key are passed over too, so the layer key you held to reach `GL_LOCK` comes up without ending it.
- **Any other key** ends the wait and does what it does.
- **`GL_LOCK` again** ends the wait.

While a layer is locked, its key works in reverse: press it and the layer goes off, let go and it comes back on. Unlock with `GL_LOCK` while you hold the key, and the layer stays off when you let go.

When something else turns the locked layer off, such as a `TO()` key, the lock is gone.

Only `MO()` keys lock. Layer-tap (`LT()`), `TT()`, `TG()` and the other layer keys count as other keys.

## Choosing the layers

By default `GL_LOCK` can lock any layer. To choose, define `is_gorilla_lockable()` in your keymap:

```c
#include "gorilla_layers.h"

bool is_gorilla_lockable(uint8_t layer) {
    return layer == LOWER || layer == RAISE;
}
```

To show a layer of your choice while the locked layer's key is held, define `gorilla_held_layer()`. It gets the locked layer and returns the layer to show, or `GL_NO_LAYER` for the default:

```c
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

List it after any module that needs to see layer keys, because a module listed after it doesn't see the layer key presses and releases it takes. For example, [dave-thompson/switcher](https://github.com/dave-thompson/qmk-modules) closes the app switcher on any key but its own, layer keys included, so it goes before this one. With the layer that holds the switcher locked, a tap of that layer's key then closes it.

## Tests

`make -C tests` builds the module on your computer against a small keymap and checks it, with no keyboard or QMK needed.
