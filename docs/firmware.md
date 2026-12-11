# Lumi5 firmware guide

## Supported hardware

The firmware targets the M5Stack Tab5 with the original ILI9881C display and GT911 touchscreen. It uses ESP-IDF 5.5.3, Espressif’s Tab5 BSP 1.0.0, and LVGL 9.6.0 from the ESP Component Registry revision `9.6.0~1`. The project defaults to the ESP32-P4 target and supports v1.x silicon. Tab5 units with an ST7123 or ST7121 panel require a BSP with drivers for that panel. [Espressif BSP v1.0.0](https://components.espressif.com/components/espressif/m5stack_tab5/versions/1.0.0/readme) · [M5Stack Tab5 hardware reference](https://docs.m5stack.com/en/core/Tab5)

## Build and flash

1. Install ESP-IDF 5.5.3 with the ESP32-P4 tools. Open an ESP-IDF terminal or source `export.sh` from your ESP-IDF checkout.
2. Keep the Tab5 Recovery checkout next to Lumi5 as `../tab5-recovery` for its client library. Configure `TAB5_RECOVERY_DIR` if the checkout is elsewhere. The merged image and full USB flash use `firmware/recovery.bin`. Building the Recovery project exports this file and `firmware/recovery_metadata.json`.
3. From the Lumi5 repository root, build the firmware. ESP-IDF downloads the BSP and LVGL on the first build.

   ```sh
   idf.py build
   ```

4. Connect the Tab5 over USB-C with a data cable. Replace `/dev/cu.usbmodemXXXX` with the board’s serial port, then flash and open the monitor.

   ```sh
   idf.py -p /dev/cu.usbmodemXXXX flash monitor
   ```

If the activated ESP-IDF environment leaves `idf.py` off `PATH`, use `python "$IDF_PATH/tools/idf.py"` in its place. If the Tab5 needs to enter download mode manually, hold **Reset/Boot** until the green LED blinks, then release it. Press `Ctrl+]` to exit the serial monitor. [M5Stack download mode](https://docs.m5stack.com/en/core/Tab5#download-mode)

Full flash installs both apps and initializes the OTA boot metadata. On first boot, select **Boot Lumi5** in Recovery. To return to Recovery from Lumi5, open **Settings → Updates → Reboot to recovery**.

The new layout keeps NVS at `0x9000` and Lumi5 at `0x10000`. It reduces LittleFS to 1,976 KiB. Back up data from the previous LittleFS partition before migrating if that partition is in use.

After boot, swipe up to unlock and swipe left from Home to open the apps view. To test rotation, open **Settings → System → Orientation**, or use the rotation toggle in the status shade.

## Wi-Fi

Open **Settings → Connectivity → Wi-Fi**, enable Wi-Fi, and select **Scan for networks**. Tap a network to connect. The firmware remembers up to 16 networks and tries the most recently selected one when Wi-Fi starts. Saved credentials survive failed connections and dropouts. Automatic retries start after 2 seconds and back off to 30 seconds. Press and hold a secured network to update its password.

The Tab5 uses a separate ESP32-C6 radio over SDIO. Both Lumi5 binaries flash the ESP32-P4. If Wi-Fi cannot start with the installed C6 firmware, use the matching ESP-Hosted 2.12.4 coprocessor project in `managed_components/espressif__esp_hosted/slave` with target `esp32c6` and SDIO transport. Flash the C6 via its dedicated download connector. [ESP-Hosted 2.12.4](https://components.espressif.com/components/espressif/esp_hosted/versions/2.12.4/readme) · [M5Stack C6 download connector and factory recovery](https://docs.m5stack.com/en/guide/tab5/c6_wifi_restore)

## Nearby Chat

**Messages → Nearby Chat** exchanges short text broadcasts with the factory Chat app on the Cardputer. With the Tab5 connected to Wi-Fi, use a 2.4 GHz access point on channel 1 so both radios share the Cardputer chat channel. If Wi-Fi uses another channel, Lumi5 keeps the connection and shows the mismatch. When the Tab5 is disconnected, Nearby Chat can use channel 1 directly. Nearby Chat history stays in memory.

Keep Wi-Fi enabled for background reception. Incoming broadcasts show a Messages banner and an unread Nearby Chat thread when you are outside the conversation. The notification list keeps the latest Nearby Chat alert. With Wi-Fi disabled, the radio listens only while the conversation is open.

The Tab5 needs both the Lumi5 P4 firmware and the chat-enabled C6 radio firmware. After a normal Lumi5 build, run `python -B tools/build_chat_radio.py` in the activated ESP-IDF environment. Install the resulting C6 release using the steps below. The build also writes `build/chat-radio/build/merged-binary.bin` for USB flashing at `0x0` through the C6 download connector. The Cardputer can keep its factory firmware. [M5Stack C6 download procedure](https://docs.m5stack.com/en/guide/tab5/c6_wifi_restore)

## C6 radio updates

In **Settings → Updates**, choose **Check for Wi-Fi firmware** to look for a release over HTTPS, then choose **Update Now** to download and install it. For an offline update, copy `c6.bin` and `c6_metadata.json` to the root of a FAT microSD card and name the metadata file `c6.json` on the card. Choose **Check microSD for C6 update**, then **Update Now**.

Lumi5 checks the image size, SHA-256, chip ID, and build before sending it over SDIO. The C6 writes to its inactive OTA slot and validates the app. The Tab5 restarts after activation. A running C6 with compatible ESP-Hosted OTA commands and a suitable OTA slot is required. Lumi5 accepts ESP-Hosted 1.x and 2.x, including the factory 1.4.1 release. M5Stack directs users with C6 firmware 1.2.0 to update through the C6 download connector. [Espressif host-driven OTA example](https://components.espressif.com/components/espressif/esp_hosted/versions/2.12.4/examples?language=en) · [M5Stack updater listing](https://m5stack.oss-cn-shenzhen.aliyuncs.com/resource/docs/static/pdf/static/zh_CN/guide/input_device/tab5_keyboard.pdf#page=1)

Increment [`radio/build_number.txt`](../radio/build_number.txt) for each radio release. The C6 build exports `firmware/c6.bin` and `firmware/c6_metadata.json`. Publish both from the same build beside the Lumi5 metadata. `c6.bin` is the app-only image used by the updater.

## Binary outputs

`idf.py build` produces both files in `build/`.

| File | Flash address | Use |
| --- | --- | --- |
| `merged-binary.bin` | `0x0` | Full installation image containing the bootloader, partition table, OTA metadata, Lumi5, and Recovery. |
| `lumi5.bin` | `0x10000` | App-only binary for Recovery or USB updates on the combined layout. |

To flash the merged image, run:

```sh
python -m esptool --chip esp32p4 --port /dev/cu.usbmodemXXXX write_flash 0x0 build/merged-binary.bin
```

The raw merged image spans the NVS region, so flashing it resets saved settings. For routine app-only updates that keep NVS and LittleFS, run:

```sh
idf.py -p /dev/cu.usbmodemXXXX app-flash monitor
```

## OTA releases

Set the firmware version, integer build number, and release notes in [`release.cmake`](../release.cmake). **Settings → About** shows the version and build compiled into the app. Update checks compare build numbers only. Increase the build number for every OTA release, including when the display version changes.

Each `idf.py build` overwrites these two files for publishing:

| File | Contents |
| --- | --- |
| `firmware/lumi5.bin` | App-only image for the Lumi5 OTA slot. |
| `firmware/metadata.json` | Image filename, size in bytes, firmware version, build number, and release notes. |

Publish both generated files from the same build in one commit on `main`. The default metadata URL is [GitHub's raw file URL for Lumi5](https://raw.githubusercontent.com/fbiego/lumi5/main/firmware/metadata.json). To use another host or branch, configure `idf.py -D LUMI5_UPDATE_URL=https://your-host/path/metadata.json build`. The metadata must be publicly accessible over HTTPS and the binary must be in the same directory.

With Wi-Fi connected, open **Settings → Updates → Check for updates**. **Check automatically** also checks when Wi-Fi connects and every six hours while connected. Devices need the combined Lumi5 and Recovery partition layout.

Publish `firmware/recovery.bin` and `firmware/recovery_metadata.json` from the same Recovery build in a single commit. The updater checks for `recovery_metadata.json` in the same HTTPS directory as the Lumi5 metadata. It offers an available Recovery build first. **Update Now** downloads the Recovery image into PSRAM, checks its size, SHA-256 and embedded build number, then writes it to the Recovery partition while Lumi5 is running. Check again after installing Recovery to see if Lumi5 has an update.

When Recovery is current or its manifest returns HTTP 404, the updater checks for a newer Lumi5 build and displays its version, build, size, and notes. **Update Now** then reboots into Recovery with the Lumi5 binary's HTTPS URL. Recovery reconnects using saved Wi-Fi credentials, downloads and verifies the app image, and writes it to the Lumi5 slot.

## Source layout

| Path | Purpose |
| --- | --- |
| [`main/`](../main) | Firmware entry point and ESP-IDF component configuration. |
| [`main/media/`](../main/media) | Camera preview and system sounds. |
| [`main/power/`](../main/power) | Battery monitoring, charging, and screen timeout and wake. |
| [`main/system/`](../main/system) | Settings storage, real-time clock, restart, and shutdown. |
| [`main/wifi/`](../main/wifi) | Wi-Fi connection management and its settings view. |
| [`components/lumia/`](../components/lumia) | LVGL Pro project, exported C code, assets, and desktop simulator. |
| [`components/lumia_firmware/`](../components/lumia_firmware) | Builds the Lumia export as an ESP-IDF component using the generated source list. |
| [`sdkconfig.defaults`](../sdkconfig.defaults) | Sets the target, flash size, PSRAM, and USB serial console defaults. |
| [`partitions.csv`](../partitions.csv) | Defines the 12 MiB Lumi5 OTA slot, the 2 MiB factory recovery slot, and shared storage. |
