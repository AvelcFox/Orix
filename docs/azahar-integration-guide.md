# Azahar Integration Guide (Stage 1 Companion Mode)

This guide explains **what to do and where** when using `azahar-emu/azahar` as the emulator test target.

> This repository (`Orix`) is a companion core/module. Azahar integration is done by adding a thin adapter in the Azahar source tree.

## 1) Recommended repository layout

Use two sibling repos:

```text
/workspace/
  Orix/      # this repo (protocol, mapping, queue, docs)
  azahar/    # git clone https://github.com/azahar-emu/azahar
```

You can include Orix in Azahar either as:

- git submodule (`third_party/orix_companion`), or
- copied source folder in `src/third_party`.

Submodule example:

```bash
git clone https://github.com/azahar-emu/azahar /workspace/azahar
git -C /workspace/azahar submodule add <YOUR_ORIX_REPO_URL> third_party/orix_companion
```

## 2) What to add in Azahar (high-level)

You need an adapter layer with 3 hooks:

1. **Capture hook** (renderer):
   - where Azahar finishes rendering the bottom screen,
   - copy/encode frame,
   - push to `LatestFrameQueue`.

2. **Network runtime** (separate thread):
   - HTTP route `/touch` returns phone web page,
   - frame stream route returns bottom-screen frames,
   - WebSocket route accepts touch events.

3. **Input hook** (core input subsystem):
   - parse incoming `TouchEvent`,
   - map coordinates with `map_phone_to_emulator(...)`,
   - inject as native touchscreen input into Azahar.

## 3) Concrete "where" to wire in Azahar

Because Azahar can change file structure over time, locate these areas by symbol responsibility:

- renderer backend files that compose top/bottom screens;
- UI/main emulation loop startup where background services can be started/stopped;
- input/touch handling path that currently receives mouse/stylus events.

Use this discovery workflow in Azahar repo:

```bash
rg -n "bottom|touch|framebuffer|screen|render" src
rg -n "mouse|stylus|touch" src
rg -n "websocket|http|server" src
```

## 4) Minimal adapter API boundary

Keep Azahar-specific code minimal with an adapter class:

```cpp
class AzaharCompanionAdapter {
public:
    void Start();
    void Stop();
    void OnBottomScreenFrame(const std::uint8_t* rgba, int width, int height, std::int64_t ts_ms);
    void OnRemoteTouch(const orix::companion::TouchEvent& event);
};
```

Internally it should use:

- `orix::companion::LatestFrameQueue`
- `orix::companion::map_phone_to_emulator`
- protocol payload shape from `TouchEvent`

## 5) Runtime UX flow (expected)

1. User enables "Phone Touchscreen" in Azahar settings.
2. Azahar starts companion server on LAN port (for example `:18080`).
3. Azahar shows QR with URL `http://<pc-ip>:18080/touch`.
4. Phone opens page and displays bottom screen stream.
5. Phone touch events drive Azahar touchscreen.

## 6) Important defaults for first working build

- Start with JPEG/MJPEG stream for fastest bring-up.
- Limit stream to ~30 FPS initially.
- Keep only latest frame (drop old frames under load).
- Prioritize input handling over video throughput.
- Add reconnect + heartbeat in phone page.

## 7) Validation checklist

- Touch at center of phone maps to center of 3DS bottom screen.
- Drag motion is continuous with no coordinate jumps.
- Temporary Wi-Fi jitter does not freeze emulation.
- Disabling companion mode restores normal local touch behavior.

## 8) What is already ready in Orix

- touch protocol model and serializer;
- coordinate mapping and letterbox handling;
- latest-frame queue primitive;
- baseline tests and CMake target.

See also `docs/stage1-companion-mvp.md`.
