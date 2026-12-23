# QMK Gorilla Layers

Lock a layer on in QMK, as QMK's own Layer Lock does, and its key flips back to the base layer, or a layer you pick, while you hold it.

- **Hold a layer and tap `GL_LOCK`**, and the layer stays on when you let go.
- **Hold the locked layer's key** and the layer goes off until you let go, showing the base layer, or a layer you pick, for as long as you hold it.
- **Tap `GL_LOCK` again** to unlock.

Say Lower has the number row on your home row, with 4 on H, and `GL_LOCK` on its bottom-right key. Hold Lower and tap that key, and H types 4 until you unlock. Hold Lower while Lower is locked, and H types h. So Lower+`GL_LOCK`, H, Lower+H types `4h`.

## Differences from QMK's Layer Lock

QMK's own [Layer Lock](https://docs.qmk.fm/features/layer_lock) (`QK_LLCK`) locks the layer you are holding when you tap it, as `GL_LOCK` does, and tapping the layer's key unlocks it.

- **The layer key is reversed, not a way out.** Holding a locked layer's key gives you the base layer back for a moment; only `GL_LOCK` unlocks.
- **One layer is locked at a time.** Locking another moves the lock to it.
- **No idle timeout.** QMK's can unlock after a time with no typing (`LAYER_LOCK_IDLE_TIMEOUT`); a Gorilla lock stays on until you unlock it.

## Keycodes

| Key | Alias | Does |
| --- | --- | --- |
| `GORILLA_LOCK` | `GL_LOCK` | Locks the layer you are holding, or unlocks |

## Locking

Put `GL_LOCK` on each layer you want to lock, where QMK's `QK_LLCK` would go. When you tap it, it looks at the highest layer on:

- **A layer it can lock** that isn't locked yet: that layer is locked, and if another layer was locked, that one goes off. The layer key you are holding comes up without turning the layer off.
- **The locked layer**, or **a layer it can't lock**: it unlocks.

A layer whose key you are still holding from locking it stays on until you let go of that key, if it is unlocked or the lock moves away, as with any `MO()` key. A layer the keymap shows while you hold the locked layer's key, through `gorilla_held_layer()`, stays on when you lock it.

While a layer is locked, its `MO()` key works in reverse: press it and the layer goes off, let go and it comes back on. Unlock with `GL_LOCK` while you hold the key, and the layer stays off when you let go.

When something else turns the locked layer off, such as a `TO()` key, the lock is gone.

`GL_LOCK` locks a layer however it was turned on, but only an `MO()` key works in reverse, and only the release of an `MO()` key is kept from turning the layer off. A layer held with `LT()` or `TT()` goes off when you let go of its key, and the lock with it.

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
