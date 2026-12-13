# Lumi5

Lumi5 is touch-first firmware for the M5Stack Tab5. Its **Lumia interface is an LVGL Pro project** with a tile-based Home screen, an app launcher, and a customizable lock screen. Swipe left from Home to browse apps, or drag down from the status bar for quick settings and media controls.


<a href="https://espverse.com/missions/lumi5"><img src="https://espverse.com/assets/images/espverse_badge.png" alt="Flashable on ESPVerse" width="200"></a>

## Features

- **Personalization** with separate Home and lock screen wallpapers, a customizable accent color, and light and dark themes.
- **Display and lock screen** with four-way auto-rotate, manual portrait and landscape modes, optional PIN protection, an idle timeout, and double-tap wake.
- **Wi-Fi and internet radio** with saved networks, automatic reconnection, and playback from direct MP3 or AAC stream links. The status view and lock screen offer playback controls and media volume.
- **ESPverse Stats** with live project, flash, board, and manufacturer totals and browsable catalogs.
- **Weather** with city search, current conditions, and a three-day forecast from Open-Meteo.
- **Live camera preview** using the Tab5’s built-in camera.
- **Clock and battery information** with manual time setting, online time sync, world clocks, and battery and charging readings.
- **Built-in games** including Falling Keys, Memory Cards, and Circuit Paths.
- **System sounds** with a startup chime and optional lock, unlock, and keyboard sounds.
- **Interface languages** include English, German, Portuguese, Hungarian, French, and Spanish.
- **Saved preferences** that are restored when the Tab5 restarts.

## Edit the Lumia UI in LVGL Pro

Open [`components/lumia/`](components/lumia/) as a project folder in **LVGL Pro Editor**. Its [`project.xml`](components/lumia/project.xml) defines the 720 × 1280 portrait and 1280 × 720 landscape preview targets.

Edit screens and components in Design or XML mode, preview your changes, then export the C code before rebuilding the Tab5 firmware. [Lumia UI project guide](components/lumia/README.md) · [LVGL Pro Editor overview](https://lvgl.io/docs/pro/editor/overview)

## Screenshots

| Lock screen | Home | App launcher |
| :---: | :---: | :---: |
| <img src="docs/screenshots/lockscreen.png" alt="Lumia lock screen with the date and time over the wallpaper" width="235"> | <img src="docs/screenshots/home.png" alt="Lumia Home screen with its tile layout" width="235"> | <img src="docs/screenshots/apps.png" alt="Lumia app launcher with a vertical list of apps" width="235"> |

![Lumia Personalization settings in landscape, with the settings menu beside the Home wallpaper picker](docs/screenshots/settings.png)

Screenshots were captured from the Lumia UI running in a desktop simulator.

## Get started

This build targets the original Tab5 display revision. See the [firmware guide](docs/firmware.md) for supported hardware, build and flash instructions, and the source layout.
