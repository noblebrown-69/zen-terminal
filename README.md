# Zen Terminal

A portable old-school C++ terminal application with zen aesthetics.

## Features

- Falling sakura animation
- Live stock quotes display
- Weather information
- Digital clock
- Rotating zen quotes
- Configurable via zenity dialogs

## Dependencies

- ncursesw
- zenity
- nlohmann/json (header-only)

## Build Instructions

1. Install dependencies:
   ```
   sudo apt update
   sudo apt install libncursesw5-dev zenity nlohmann-json3-dev
   ```

2. Build:
   ```
   make
   ```

3. Run:
   ```
   ./zenterminal
   ```

## Usage

- Press 'S' to configure stock symbols via zenity dialog
- Press 'W' to set zip code for weather
- Press 'Q' to quit

Config is saved in config.json.