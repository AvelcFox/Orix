# Orix

Companion-mode Stage 1 scaffolding for a 3DS emulator workflow where the main desktop window keeps only the top screen and the bottom touch screen is streamed to a phone.

## Included now

- core touch protocol data model and serializer;
- coordinate calibration and mapping utilities;
- low-latency latest-frame queue primitive;
- CMake build + baseline tests.

## Build and test

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Stage 1 development notes

See [`docs/stage1-companion-mvp.md`](docs/stage1-companion-mvp.md).


## Azahar quick start

If you plan to test with `azahar-emu/azahar`, follow:

- [`docs/azahar-integration-guide.md`](docs/azahar-integration-guide.md)

This explains exactly what to wire into Azahar (capture hook, network runtime, and touch injection).
