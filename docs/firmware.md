# Lumi5 firmware guide

## Supported hardware

The firmware targets the M5Stack Tab5 with the original ILI9881C display and GT911 touchscreen. It uses ESP-IDF 5.5.3, Espressif’s Tab5 BSP 1.0.0, and LVGL 9.6.0 from the ESP Component Registry revision `9.6.0~1`. The project defaults to the ESP32-P4 target and supports v1.x silicon. Tab5 units with an ST7123 or ST7121 panel require a BSP with drivers for that panel. [Espressif BSP v1.0.0](https://components.espressif.com/components/espressif/m5stack_tab5/versions/1.0.0/readme) · [M5Stack Tab5 hardware reference](https://docs.m5stack.com/en/core/Tab5)

## Build and flash

1. Install ESP-IDF 5.5.3 with the ESP32-P4 tools. Open an ESP-IDF terminal or source `export.sh` from your ESP-IDF checkout.
2. From the Lumi5 repository root, build the firmware. ESP-IDF downloads the BSP and LVGL on the first build.

   ```sh
   idf.py build
   ```

3. Connect the Tab5 over USB-C with a data cable. Replace `/dev/cu.usbmodemXXXX` with the board’s serial port, then flash and open the monitor.

   ```sh
   idf.py -p /dev/cu.usbmodemXXXX flash monitor
   ```

If the activated ESP-IDF environment leaves `idf.py` off `PATH`, use `python "$IDF_PATH/tools/idf.py"` in its place. If the Tab5 needs to enter download mode manually, hold **Reset/Boot** until the green LED blinks, then release it. Press `Ctrl+]` to exit the serial monitor. [M5Stack download mode](https://docs.m5stack.com/en/core/Tab5#download-mode)

After boot, swipe up to unlock and swipe left from Home to open the apps view. To test rotation, open **Settings → System → Orientation**, or use the rotation toggle in the status shade.

## Binary outputs

`idf.py build` produces both files in `build/`.

| File | Flash address | Use |
| --- | --- | --- |
| `merged-binary.bin` | `0x0` | Full installation image containing the bootloader, partition table, and app. |
| `lumi5.bin` | `0x10000` | App-only update for a device that already uses the Lumi5 partition table. |

To flash the merged image, run:

```sh
python -m esptool --chip esp32p4 --port /dev/cu.usbmodemXXXX write_flash 0x0 build/merged-binary.bin
```

The raw merged image spans the NVS region, so flashing it resets saved settings. For routine app-only updates that keep NVS and LittleFS, run:

```sh
idf.py -p /dev/cu.usbmodemXXXX app-flash monitor
```

## Source layout

| Path | Purpose |
| --- | --- |
| [`main/`](../main) | Initializes the BSP and connects the Lumia UI to the display, touch, camera, speaker, clock, battery, and settings storage. |
| [`components/lumia/`](../components/lumia) | LVGL Pro project, exported C code, assets, and desktop simulator. |
| [`components/lumia_firmware/`](../components/lumia_firmware) | Builds the Lumia export as an ESP-IDF component using the generated source list. |
| [`sdkconfig.defaults`](../sdkconfig.defaults) | Sets the target, flash size, PSRAM, and USB serial console defaults. |
| [`partitions.csv`](../partitions.csv) | Defines the 12 MiB factory app slot, the NVS partition, and LittleFS storage. |
