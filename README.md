# Standalone Quest Native Mod Template (`librzmod.so`)

Minimal starter template for compiling a standalone Meta Quest (`arm64-v8a` Android) `.so` shared library using **Android NDK r27d**, GitHub Codespaces, or GitHub Actions.

> **Note:** Standalone Meta Quest headsets run Android (ARM64) and load `.so` (ELF shared object) libraries, not Windows `.dll` files.

## Files Included

- `rzmod.cpp` — Starter C++ template with a constructor entry point (`rzmod_entry`), background `pthread`, Android logging (`__android_log_print`), and `dlsym` stubs for `libil2cpp.so`.
- `build.sh` — Downloads Android NDK `r27d` if missing and compiles `rzmod.cpp` into `build/librzmod.so`.
- `.devcontainer/devcontainer.json` — Ready-to-use GitHub Codespaces configuration.
- `.github/workflows/build.yml` — GitHub Actions workflow that builds and uploads `librzmod.so` as a downloadable artifact on every push or manual run.

## Build in GitHub Codespaces

1. Upload these files to a GitHub repository.
2. Click **Code → Codespaces → Create codespace on main**.
3. In the Codespace terminal, run:
   ```bash
   ./build.sh
   ```
4. Your compiled library will be at `build/librzmod.so`.

## Build with GitHub Actions

1. Push to `main` (or trigger **Actions → Build librzmod.so → Run workflow**).
2. Open the completed workflow run and download the `librzmod-arm64` artifact.

## Customize

- Change the output name by running:
  ```bash
  OUT_NAME=libmymod.so ./build.sh
  ```
- Change the Android API level (default `29`):
  ```bash
  API_LEVEL=29 ./build.sh
  ```
