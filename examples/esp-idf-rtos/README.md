# ESP-IDF RTOS example of the Bleskomat module pattern

This folder is a small ESP-IDF firmware sketch of the same structure used by the Arduino firmware in this repository. It keeps the module layout, facades, and private driver state. Runtime work runs in FreeRTOS tasks and queues instead of `setup()` / `loop()`.

## Pattern kept from the original firmware

- One public header and one source file per module.
- Each module exposes a C++ namespace of free functions.
- Mutable state lives in an anonymous namespace inside the `.cpp` file.
- Hardware variants sit behind a facade (`coinAcceptor` chooses `hx616` or `dg600f`; `screen` talks to `screen_console`).
- Pins, device type, and timings come from `config`.
- `app_main()` only starts services. Application rules live in `app`.
- Drivers never include application headers. The app never includes driver headers.

## What changed for ESP-IDF / FreeRTOS

| Original Arduino firmware | This example |
|---|---|
| `setup()` / `loop()` | `app_main()` starts modules, then tasks run |
| `module::loop()` polling | Each hardware module owns a task |
| Shared cooperative loop in `main.cpp` | `app` task waits on an event queue |
| GPIO / UART ISRs or Arduino serial buffers | ISR or UART driver posts to a module queue |
| `Preferences` / NVS | ESP-IDF `nvs_open` / `nvs_get_str` |
| `Serial` logging | `logger` over `ESP_LOGx` |
| TFT driver | Console screen driver, same facade |

The event queue is the RTOS replacement for `runAppLoop()`. Coin and button tasks publish `coinAccepted` / `buttonPressed`. The app task applies the same screen and inhibit rules as the original firmware.

## Layout

```
examples/esp-idf-rtos/
  CMakeLists.txt
  sdkconfig.defaults
  main/
    CMakeLists.txt
    app_main.cpp
  include/
    app.h
    button.h
    coin-acceptor.h
    coin-acceptor/dg600f.h
    coin-acceptor/hx616.h
    config.h
    events.h
    logger.h
    screen.h
    screen/console.h
    util.h
  src/
    app.cpp
    button.cpp
    coin-acceptor.cpp
    coin-acceptor/dg600f.cpp
    coin-acceptor/hx616.cpp
    config.cpp
    events.cpp
    logger.cpp
    screen.cpp
    screen/console.cpp
    util.cpp
```

## Startup order

1. NVS
2. `config::init()`
3. `logger::init()`
4. `events::init()`
5. `screen::init()`
6. `coinAcceptor::init()` — starts the selected driver task
7. `button::init()` — starts the button task
8. `app::start()` — starts the application task

## Build

Requires ESP-IDF 5.x on `PATH`:

```bash
cd examples/esp-idf-rtos
idf.py set-target esp32
idf.py build
```

Default device type is `hx616`. Change `coinAcceptorType` in `src/config.cpp` defaults, or store the same key in NVS namespace `rtos_pattern`.

## Adding another driver

1. Add `include/coin-acceptor/<name>.h` and `src/coin-acceptor/<name>.cpp` with the same functions as the other coin drivers.
2. Dispatch to it from `src/coin-acceptor.cpp`.
3. Keep UART, GPIO, and protocol details inside that driver.
4. Post `events::Type::coinAccepted` when value is credited.
