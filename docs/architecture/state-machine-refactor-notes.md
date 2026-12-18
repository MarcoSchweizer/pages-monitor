# Modular State Machine Refactor - Architecture Notes

## 🏗️ Overall Architecture Vision

The refactor transforms a monolithic main.cpp into a **clean, modular state machine** where:

- `main.cpp` contains ONLY the state machine loop (`setup()` + `loop()`)
- Each module has dedicated `.h` and `.cpp` files
- All state is centralized in `AppContext`
- Hardware interactions go through abstracted modules
- Error handling uses bitmask flags

## 📦 Module Map

| Module | Header | Source | Responsibilities |
|--------|--------|--------|------------------|
| **Audio** | `include/audio.h` | `src/audio.cpp` | Piezo feedback, alarms, user interaction sounds |
| **GPIO** | `include/gpio.h` | `src/gpio.cpp` | Hardware abstraction, interrupts, sensors |
| **Network** | `include/net_manager.h` | `src/net_manager.cpp` | WiFi, NTP, connectivity, OTA updates |
| **Display** | `include/display_manager.h` | `src/display_manager.cpp` | ST7789 TFT, rendering, power control |
| **Sleep** | `include/sleep_manager.h` | `src/sleep_manager.cpp` | Power management, low-power modes |
| **UI Controller** | `include/ui_controller.h` | `src/ui_controller.cpp` | Button input, menu navigation, parameter editing |
| **EFA Client** | `include/efa_client.h` | `src/efa_client.cpp` | Fetching departures from EFA API |
| **OTA Manager** | `include/ota_manager.h` | `src/ota_manager.cpp` | Firmware update from GitLab |
| **Types & Config** | `include/types.h` + `config.h` | - | Shared data structures, constants |

## 🔄 State Machine Flow

```
┌────────────────────────────────────────────────────────────────────────┐
│                   SYSTEM STATE MACHINE                                 │
├────────────────────────────────────────────────────────────────────────┤
│ State          | Actions                                │ Triggers     │
├────────────────┼────────────────────────────────────────┼──────────────┤
│ INIT           │ Initialize all modules                 │ Error check  │
│ CHECK_OTA      │ Check if update available              │ OTA timer    │
│ PERFORM_UPDATE │ Download and flash new firmware        │ OTA module   │
│ FETCH_DISPLAY  │ Fetch departures, update display       │ Timer (40s)  │
│ IDLE           │ Handle UI, audio, sleep triggers       │ -            │
│ LIGHT_SLEEP    │ Enter low-power waiting mode           │ Time/Btn     │
│ CONNECTING     │ Re-establish WiFi & time sync          │ WiFi loss    │
│ SYS_ERROR      │ Display error, wait for recovery       │ Any error    │
└────────────────────────────────────────────────────────────────────────┘
```

## 🔧 Key Data Structures

### `AppContext` (`types.h`)

```cpp
struct AppContext {
    UiPage   currentPage = UiPage::MAIN_BOARD;
    MenuItem selectedMenuItem = MenuItem::EXIT;

    bool     displayOn = true;
    bool     alertEnabled = true;
    bool     buzzerRinging = false;
    bool     buzzerSnoozed = false;

    float    brightnessFactor = 1.00f;
    uint8_t  alertOffsetMin = 4;
    uint32_t lastInteractionMs = 0;
};
```

### `SystemState` (`types.h`)

States:
- `INIT` - Initialization phase
- `CHECK_OTA` - Check for firmware updates
- `PERFORM_UPDATE` - Flash new firmware
- `FETCH_DISPLAY` - Fetch departures and update display
- `IDLE` - Wait for input or timer events
- `LIGHT_SLEEP` - Low-power mode
- `CONNECTING` - Reconnecting to network
- `SYS_ERROR` - Unrecoverable system error

### `ErrorCode` (`types.h`) 🔍

Bitmask (uint16_t) with these flags:
- `GPIO_ERR` - Generic GPIO failure
- `DISPLAY_ERR` - Display communication error
- `WIFI_ERR` - Network connection error
- `TIME_ERR` - Time synchronization error
- `OTA_ERR` - OTA update error
- `EFA_ERR` - EFA API fetch error
- `AUDIO_ERR` - Audio subsystem error
- `SYS_ERR` - System configuration error

## 🚦 Inter-Module Communication

### Module ↔ Main State Machine

**Main passes context to modules:**
```cpp
// In state machine:
alarmCheck(ctx);                      // Check if alarm should sound (Policy)
displayRenderActivePage(ctx);         // Show current UI
audioUpdate();                        // Advance audio state (Ton-Engine)
alarmUpdate(ctx);                     // Auto-Stop bei erreichter Abfahrt
```

**Modules set state in context:**
```cpp
// In modules:
ctx.buzzerRinging = true;            // Audio module
ctx.currentPage = SETTINGS_MENU;      // UI controller
ctx.displayOn = false;                // Sleep manager
```

### State Flow within Main Loop

```cpp
void loop() {
    switch (state) {
        case FETCH_DISPLAY:
            if (efaFetchDepartures()) {
                alarmCheck(ctx);
                displayRenderActivePage(ctx);
                state = IDLE;
            } else {
                error |= EFA_ERR;
                state = IDLE;
            }
            break;

        case IDLE:
            // Non-blocking operations:
            handleUiInput(pollButtonGesture(), ctx);
            audioUpdate();
            displayApplyBrightness(readLdrRaw(), ctx.brightnessFactor);
            
            // Background tasks when UI not busy:
            if (!uiIsBusy(ctx)) {
                if (takeOtaDueFlag()) state = CHECK_OTA;
                else if (takeFetchDueFlag()) state = FETCH_DISPLAY;
                else if (sleepShouldEnter(ctx)) state = LIGHT_SLEEP;
            }
            break;
    }
}
```

## ⚡ Interrupt & Timer System

### GPIO Module (`src/gpio.cpp`)

- **Button interrupt** on GPIO0 (INPUT_PULLUP)
- **Timer 40s** for fetch triggers
- **Timer 24h** for OTA checks
- All flags are **volatile** for ISR safety

### Timer Configuration

```cpp
// In gpio.cpp, timersInit():
// timer1_attach_interrupt(FLAG_FETCH_TIMER, onTimer40s);
// timer2_attach_interrupt(FLAG_OTA_TIMER, onTimer24h);
```

## 🎯 Key Design Decisions

### 1. Hardware Abstraction First

- GPIO0 → Button (with pull-up)
- GPIO4 → Buzzer (PWM)
- A0 → LDR (analog input)
- GPIO16 → Display backlight power control

### 2. ESP8266 Memory Constraints

- **SRAM**: ~80KB available
- **Flash**: 4MB (plenty for firmware)
- All modules designed to **avoid large allocations**
- `std::vector` used carefully only in EFA client

### 3. Non-Blocking Principles

**Modules never block:**
- `audioUpdate()` runs non-blocking
- `displayRenderActivePage()` is lightweight
- All hardware modules have minimal overhead

**Blocking operations:**
- WiFi connection (timeout handled in module)
- EFA API fetch (limited response size)
- OTA download (flash write)
- Minimized to prevent system hangs

### 4. Power Management Strategy

**Light Sleep** (`sleepShouldEnter()`):
- Triggered when: Night time + low light + inactivity + network idle
- Disables display backlight
- Waits for button press or RTC timeout

**Deep Sleep** (planned):
- Deeper power saving
- Wake on RTC timer or external interrupt

### 5. Error Recovery Strategy

Recovery flows:
1. **WiFi failure** → `CONNECTING` state → retry → back to IDLE
2. **OTA failure** → return to IDLE, retry on next cycle
3. **EFA failure** → retry once, show error
4. **System errors** → `SYS_ERROR` state until condition clears

## 🛠️ Module Functionality Details

### Audio Module
```
Responsibilities:
├── Startup melody (brief tones on boot)
├── Alarm tones (continuous until snoozed or timeout)
├── User feedback (button presses)
├── Snooze functionality (delayed alarm)
├── Volume control with persistence
└── Non-blocking tone generation
```

### GPIO Module
```
Hardware Control:
├── Button detection (ISR + debounce)
├── Buzzer output (PWM)
├── LDR reading (analog)
├── Display power control
├── Timer management
└── Interface to all hardware
```

### Network Manager
```
Connectivity:
├── WiFi connection with exponential backoff
├── NTP time synchronization
├── Low-power WiFi modes
├── Network availability checking
├── Persistent credentials storage
└── OTA update orchestration
```

### UI Controller
```
User Interaction:
├── Button gesture recognition (short/double/long)
├── Three-page navigation:
│   ├── Main Board (departures monitor)
│   ├── Settings Menu (exit, brightness, alert, firmware)
│   └── Parameter Editor (inline value editing)
├── Menu navigation
├── Parameter adjustment
└── Interaction timeout management
```

### Sleep Manager
```
Power Management:
├── Night mode detection (21:00-06:00)
├── Light level sensing
├── Inactivity timeout (5 minutes)
├── Display dimming
├── Light sleep entry/exit
└── Deep sleep planning
```

## 🔒 Thread Safety & ISR Considerations

### Critical Sections

1. **ISR Flags**: `volatile` keyword mandatory
2. **GPIO Operations**: Atomic updates where necessary
3. **Shared State**: Only `AppContext` is shared between ISR and loop()
4. **Timer Interrupts**: Minimal work in callbacks

### ESP8266 Constraints

- **Interrupts** must be IRAM_ATTR for performance
- **ISRs** should mark flags and exit quickly
- **Main loop** does all processing of flag results
- **No blocking operations** in ISRs

## 📊 Performance Considerations

### Memory Usage Targets
| Component | Target Memory | Current Usage |
|-----------|---------------|---------------|
| AppContext | < 50 bytes | ~30 bytes |
| System State | < 10 bytes | 1 byte (enum) |
| Error Flags | < 2 bytes | 2 bytes (uint16) |
| **Total main overhead** | **< 1KB** | Good |

### CPU Usage Optimization

- Background tasks run only when UI not busy
- Timers trigger events without loop() polling
- Hardware modules use efficient algorithms
- Non-blocking I/O where possible

## ✅ Next Steps (Implementation Priority)

### Phase 1: Stable Core (Complete)
- [x] Core state machine
- [x] Module interfaces defined
- [x] Error handling system
- [x] Power control flows

### Phase 2: Module Implementation 🚀
- [ ] `src/gpio.cpp` - Full ISR implementation
- [ ] `src/net_manager.cpp` - WiFi + NTP full implementation
- [ ] `src/audio.cpp` - Tone generation with PWM
- [ ] `src/sleep_manager.cpp` - Sleep modes with wake sources
- [ ] `src/ui_controller.cpp` - Navigation system

### Phase 3: Integration & Testing
- [ ] Wire all modules into state machine
- [ ] Test ISR safety
- [ ] Validate memory usage
- [ ] Performance profiling on device
- [ ] Error scenario testing

## 🔍 Debugging & Diagnostics

### Console Output Design

Use consistent serial output levels:
```cpp
Serial.printf("[WIFI] %sconnected\n", wifiConnected ? "" : "dis");
Serial.printf("[STATE] State: %d\n", static_cast<int>(state));
Serial.printf("[APP] Brightness: %.1f%%\n", ctx.brightnessFactor * 100);
```

### Built-in Test Patterns

Consider adding test menus:
- Display test patterns
- Audio test tones
- Network connectivity check
- LDR sensor reading
- Button response test

## 🎓 Design Principles Applied

1. **Single Responsibility Principle** - Each module does one thing well
2. **Dependency Inversion** - Modules depend on abstractions (interfaces)
3. **State Pattern** - Clear state transitions
4. **Open/Closed** - Easy to add new features without modifying core
5. **Resource Awareness** - Designed for ESP8266 memory constraints
6. **Fail Fast** - Errors detected early, clear recovery paths
7. **Non-Blocking** - All hardware operations designed to not block

## ⚠️ Common Pitfalls to Avoid

1. **ISR Safety** - Always use volatile and keep ISR routines minimal
2. **Memory Waste** - Avoid large objects on stack or heap
3. **Blocking Operations** - Never use delay() in ESP8266 applications
4. **Timer Overflow** - Use millis() differences, not cumulative time
5. **Magic Numbers** - All constants should be named and defined
6. **Direct Hardware Access** - Always use module interfaces, never access GPIO directly

## 📚 Related Documentation

- [`AGENTS.md`](../AGENTS.md) - Project conventions
- [`config.h`](../../include/config.h) - Hardware configuration
- [`secrets.example.h`](../../include/secrets.example.h) - Network credentials
- [`platformio.ini`](../../platformio.ini) - Build configuration

---

**Last Updated:** December 2026  
**Architecture Version:** 2.0.0-modular-refactor  
**Target Hardware:** ESP8266 NodeMCU v1.0