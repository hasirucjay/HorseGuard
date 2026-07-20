# HorseGuard

A standalone Red Dead Redemption 2 Online crash-protection DLL. Inject it into your RDR2 process to intercept and block a wide range of malicious actions from attackers (modders) — crash attempts, remote kicks, entity flooding, scripted event abuse, and more.

Inspired by [HorseMenu](https://github.com/YimMenu/HorseMenu).

## Features

**Crash & Kick Protection**
- Blocks sync tree manipulation crashes and mount/vehicle kick attempts
- Intercepts session-split kicks via ACE host data inspection
- Patches trailer detach and lasso attachment crash vectors
- Blocks remote native call events and scripted game event abuse

**Explosion & Grief Prevention**
- Blocks explosion, fire, and particle effect spam from attackers
- Guards against ped/vehicle/object entity flooding (rate-limited per player)
- Blocks give/request control abuse and proximity griefing

**Telemetry Blocking**
- Suppresses reporting of sensitive metrics (cheat flags, hardware IDs, cash creation events, PC settings) to Rockstar servers
- Optionally blocks or logs all outgoing telemetry

**Network Hardening**
- Forces relay connections to block certain peer-based kick methods
- Low-level packet-level interception and logging
- Presence event and server RPC logging

**Entity Removal**
- Automatically force-removes entities owned by attackers within 5 metres of the local player every tick

**Anti-AFK**
- Prevents AFK kicks by writing to the relevant script global every tick

**Detection Tracking**
Tracks per-player detections across 11 categories:
`TRIED_CRASH_PLAYER`, `TRIED_KICK_PLAYER`, `MODDER_EVENTS`, `TRIED_ATTACH`, `REMOTE_TELEPORT`, `INVALID_PLAYER_MODEL`, `SPOOFING_ROCKSTAR_ID`, `SPOOFING_IP`, `SPOOFING_NAME`, `SPOOFING_VC`, `USED_SPECTATE`

## Requirements

- Windows 10/11 x64
- Visual Studio 2022 with the **Desktop development with C++** workload
- CMake 3.5 or newer (bundled with Visual Studio)
- Red Dead Redemption 2 (PC)

## Building

All dependencies are fetched automatically by CMake on first configure. No manual dependency installation is required.

**Visual Studio**

1. Open the `HorseGuard` folder in Visual Studio (`File → Open → Folder`).
2. Select the `x64-Release` or `x64-Debug` preset from the configuration dropdown.
3. Build with `Ctrl+Shift+B` or `Build → Build All`.

**Command Line**

```bat
cmake --preset x64-Release
cmake --build --preset x64-Release
```

Output: `out/build/x64-Release/HorseGuard.dll`

### Build Presets

| Preset | Config | Notes |
|---|---|---|
| `x64-Release` | RelWithDebInfo | LTCG, link-time optimisation, symbols retained |
| `x64-Debug` | Debug | Full debug info, no optimisations |

## Usage

1. Launch Red Dead Redemption 2 and enter an Online session.
2. Inject `HorseGuard.dll` into the `RDR2.exe` process using any standard DLL injector.
3. Logs are written to `%AppData%\HorseGuard\horseguard.log`.
4. Press `END` to cleanly unload the DLL.

## Dependencies

| Library | Purpose |
|---|---|
| [MinHook](https://github.com/TsudaKageyu/minhook) | x64 API hooking |
| [AsyncLogger](https://github.com/Yimura/AsyncLogger) | Asynchronous structured logging |
| [nlohmann/json](https://github.com/nlohmann/json) | JSON parsing |
| [RDR-Classes](https://github.com/YimMenu/RDR-Classes) | RDR2 internal class definitions |
| dbghelp (Windows SDK) | Stack traces |

## Project Structure

```
HorseGuard/
├── src/
│   ├── main.cpp                    DLL entry point and main loop
│   ├── common.hpp                  Global includes and log stream definitions
│   ├── core/
│   │   ├── hooking/                Hook framework (DetourHook, CallHook, MinHook wrapper)
│   │   ├── memory/                 Pattern scanner, module manager, pointer calculator
│   │   ├── commands/               BoolCommand feature flags
│   │   ├── frontend/               Notification helpers
│   │   ├── logger/                 LogHelper, stack trace, exception handler
│   │   ├── filemgr/                File utilities
│   │   └── misc/                   Rate limiter
│   ├── game/
│   │   ├── backend/                Self, Players, Protections, Detections, EntityRemoval, AntiAfk
│   │   ├── hooks/
│   │   │   ├── Anticheat/          Telemetry blocking hooks
│   │   │   ├── Protections/        ~20 crash/kick/grief protection hooks
│   │   │   ├── Misc/               Miscellaneous hooks
│   │   │   └── Info/               Player join/leave hooks
│   │   ├── pointers/               Raw memory pointer definitions
│   │   └── rdr/                    RDR2 wrappers (Player, Ped, Vehicle, Pools, Natives, etc.)
│   └── util/                       JOAAT hash, helpers, chat, hex utilities
└── cmake/                          FetchContent modules for each dependency
```

## Disclaimer

This project is intended for educational and security research purposes. Use it only on your own account and in accordance with Rockstar's Terms of Service. The authors are not responsible for any bans or other consequences resulting from its use.
