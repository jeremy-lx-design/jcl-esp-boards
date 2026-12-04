# jcl-esp-boards

Board profiles: pins, capabilities and probing for optional parts.

One header per board in `include/boards/` (Espressif DevKitC S3/C6 with RGB LED, Waveshare ESP32-S3-AMOLED-1.91) with its pins, capabilities found at boot (LED, button, screen, touch), the shared I2C bus and touch input. `boards/<id>.defaults` holds a board's sdkconfig fragment (flash size, PSRAM) when it needs one.

In the project's CMakeLists.txt, after `include(project.cmake)` and before `project()`:

```cmake
include(../libs/jcl-esp-boards/jcl_board.cmake)
```

then pick the board with `idf.py -D JCL_BOARD=ws-amoled-191 build` (default `devkit`; also `freenove-s3-28`). Any `JCL_BOARD_*` value (LED pin, button, OLED, Wi-Fi TX power) can be overridden in the project's `jcl_config.h`. To add a board, add `include/boards/<id>.h` and one line in `jcl_board.h`.

Part of the jcl libraries (category: ESP firmware). Used by [ble-tracking](https://github.com/jeremy-lx-design/ble-tracking).

## API

- `jcl_board.h`

## Dependencies

- [jcl-esp-base](https://github.com/jeremy-lx-design/jcl-esp-base)
- ESP-IDF gpio / i2c drivers

jcl libraries don't include their dependencies as submodules: the project
using them adds every jcl library it needs, once, side by side.

## Use

```
git submodule add https://github.com/jeremy-lx-design/jcl-esp-boards libs/jcl-esp-boards
```

ESP-IDF: add the folder to `EXTRA_COMPONENT_DIRS` in your project's CMakeLists.txt and
`REQUIRES jcl-esp-boards` in your component.

## License

MIT, see LICENSE.
