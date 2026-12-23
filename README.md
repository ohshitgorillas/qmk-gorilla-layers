# QMK Gorilla Layers

A layer lock for QMK that works like QMK's own Layer Lock, with one twist: while a layer is locked, holding its key takes you back to the base layer.

- **Lock:** hold a layer and tap `GL_LOCK`. The layer stays on when you let go.
- **Peek at the base layer:** hold the locked layer's key. The base layer is back until you let go.
- **Unlock:** tap `GL_LOCK` again.

## Example

Lower has 4 on H, and `GL_LOCK` on its bottom-right key. Hold Lower, tap `GL_LOCK` and let go: Lower is locked, and H types 4. Hold Lower again and H types h. Let go, and H types 4 again.

## How it differs from QMK's Layer Lock

`GL_LOCK` locks a layer the same way as QMK's [Layer Lock](https://docs.qmk.fm/features/layer_lock) key, `QK_LLCK`. The differences:

- **The layer key doesn't unlock.** With `QK_LLCK`, tapping a locked layer's key unlocks it. With `GL_LOCK`, holding that key gives you the base layer until you let go. Only `GL_LOCK` unlocks.
- **One lock at a time.** Locking a second layer unlocks the first.
- **No idle timeout.** QMK can unlock after a set time with no typing (`LAYER_LOCK_IDLE_TIMEOUT`). A Gorilla lock stays on until you unlock it.

## Keycodes

| Key | Alias | Does |
| --- | --- | --- |
| `GORILLA_LOCK` | `GL_LOCK` | Locks the highest active layer, or unlocks |

## How `GL_LOCK` decides

Put `GL_LOCK` on each layer you want to lock, where you would put `QK_LLCK`. When you tap it, it checks the highest active layer:

- If the keymap lets that layer be locked and it isn't locked yet, `GL_LOCK` locks it, and any other locked layer turns off.
- Otherwise, `GL_LOCK` unlocks.

Letting go of the layer key you held to reach `GL_LOCK` doesn't turn the layer off.

## While a layer is locked

- Its `MO()` key works in reverse: press it and the layer turns off, let go and the layer comes back.
- If you unlock while holding that key, the layer stays off when you let go.
- If something else turns the layer off, such as a `TO()` key, the lock ends.

## Edge cases

- If you unlock, or lock another layer, while still holding the key you locked with, that layer stays on until you let go of the key, like any `MO()` layer.
- If you lock the layer that `gorilla_held_layer()` is showing, it stays on when you let go of the key that showed it.
- `GL_LOCK` locks a layer however it was turned on, but only `MO()` keys work in reverse. A layer held with `LT()` or `TT()` turns off when you let go of its key, and the lock ends with it.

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

List it after any module that needs to see layer keys. Gorilla Layers takes some layer key presses and releases for itself, and a module listed after it never sees them. For example, [dave-thompson/switcher](https://github.com/dave-thompson/qmk-modules) closes the app switcher on any key except its own, layer keys included, so list it first. Then, with the switcher's layer locked, tapping that layer's key closes the switcher.

## Tests

`make -C tests` builds the module on your computer against a small keymap and checks it, with no keyboard or QMK needed.
