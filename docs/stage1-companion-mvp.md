# Stage 1: Native Companion MVP (Bottom Screen on Phone)

This document starts implementation for the first phase:

- keep only the main 3DS screen on desktop;
- move the touch screen to a phone companion client over LAN;
- keep architecture compatible with a later WebRTC upgrade.

## Done in this commit

- Introduced a transport-agnostic touch protocol model (`TouchEvent`, phases, JSON serializer).
- Introduced coordinate calibration and mapping from phone normalized space to 3DS pixel space.
- Introduced a single-slot latest-frame queue for low-latency streaming pipelines.
- Added baseline CMake project + tests to validate protocol + mapping behavior.

## Integration checklist for emulator core

1. Add `BottomScreenCapture` hook in renderer after bottom framebuffer is finalized.
2. Push compressed frame packets into `LatestFrameQueue` from a non-blocking producer path.
3. Run network server on separate thread:
   - HTTP endpoint for phone page (`/touch`)
   - stream endpoint for bottom screen
   - WebSocket endpoint for touch input
4. Parse incoming touch payloads into `TouchEvent`.
5. Convert normalized coordinates using `map_phone_to_emulator(...)` and inject into emulator input subsystem.
6. Expose QR code + session status in emulator UI.

## Next step (Stage 1 completion)

- Implement actual LAN HTTP + WebSocket server transport.
- Add mobile web client page with gesture suppression and reconnection.
- Add telemetry: frame latency, input RTT, dropped frame counters.

## Stage 2 migration path

After MVP is stable, replace stream + input transport implementation with WebRTC while preserving:

- `TouchEvent` data model
- calibration mapping
- capture queue semantics
