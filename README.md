# Non-Iron TagReader for Home Assistant
Easy do‑it‑yourself NFC tag reader kit that requires no soldering.
Snap‑together hardware and simple self‑updating firmware make it perfect for Home Assistant enthusiasts who want a working NFC reader without any special tools.

<img width="1024" alt="8140B74D-A338-42EC-99B6-5AE2DA920D0A_1_105_c" src="https://github.com/user-attachments/assets/b7cdf02e-fb5a-4fdf-8237-ef33800cd697" />

## Why this TagReader

- Uses off‑the‑shelf parts that are easy to buy and ship worldwide
- No soldering iron required
- Many community members report that [Adonno's tagreader](https://github.com/adonno/tagreader) is often unavailable, so this project offers an accessible alternative

<img width="1024" alt="29104098-5D70-4B83-9D7E-D727CBF481E4_1_105_c" src="https://github.com/user-attachments/assets/d175fd05-8561-4544-838a-a852ba9fb2ac" />

# Non-Iron TagReader Bill-of-Materials

- Atom Lite controller [M5Stack Official Store on AliExpress](https://s.click.aliexpress.com/e/_c4rw1K9V) \
<img width="200" src="https://shop.m5stack.com/cdn/shop/products/3_2e4a5d8d-c739-405a-9494-431e2edec8ae_1200x1200.jpg" />

- RFID unit [M5Stack on AliExpress](https://s.click.aliexpress.com/e/_c3JSZivv) \
<img width="200" src="https://shop.m5stack.com/cdn/shop/products/4_7fde30d8-7a26-46a8-9d48-d11a90fbfb7c_1200x1200.jpg" />

- 3D‑printed enclosure: download the case models [here](https://github.com/luka6000/non-iron-tagreader/tree/main/STLs) or order a print through the JLC3DP service [here](https://jlc3dp.com/3d-models/detail/MX14062-case-for-Non-Iron-TagReader-for-Home-Assistant/?from=VRRKTGMREGSG). For best results, I suggest SLA resin with selectable color and surface finish. You can also check Slant3D Portals service [here](https://teleportpod.com/portal/751bada5-ca11-440a-af45-6d9e2cf4d589?item=5013)

# Quickstart

- Get the enclosure: print or buy. It is also safe to use M5Stack components without any additional case.
- Assemble using snap‑and‑fit connectors. Screws and inserts are optional.
- Flash the firmware with ESP Web Tools below.
- Use the Home Assistant mobile app to onboard the reader via Bluetooth.
- Enjoy using it!

<img width="512" alt="0751A343-CC22-42AC-964D-BEB275F40BFD_1_105_c" src="https://github.com/user-attachments/assets/8b370d38-9ad7-43d7-9deb-2822c7fe524e" />
<img width="512" alt="26D234FC-385A-40DF-85D2-9831F5BE95D2_1_105_c" src="https://github.com/user-attachments/assets/6f2a9b71-5669-4994-b3f9-5994cf393bac" />

# Firmware

Connect one reader to the four-pin Grove port. Select the **board and reader** before flashing. The original enclosure and shopping list cover the ATOM Lite and RFID unit. Check fit before printing for other combinations.

| Controller | Processor and flash | Grove SDA / SCL | GRB LED | Active-low button |
|---|---|---|---|---|
| [ATOM Lite](https://docs.m5stack.com/en/core/ATOM%20Lite) | ESP32-PICO-D4, 4 MB | GPIO26 / GPIO32 | SK6812 on GPIO27 | GPIO39 |
| [ATOM S3 Lite](https://docs.m5stack.com/en/core/AtomS3%20Lite) | ESP32-S3FN8, 8 MB | GPIO2 / GPIO1 | WS2812C on GPIO35 | GPIO41 |

See the [S3 Lite pin map](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/471/C124_PinMap_01.jpg) and [M5Stack button handling](https://github.com/m5stack/M5Unified/blob/master/src/M5Unified.inl). Both builds use ESP-IDF at 80 MHz and one RGB LED. ESPHome uses WS2812 timing for the WS2812C.

## Build and install

Use ESPHome with [the factory configuration](non-iron-tagreader.factory.yaml). Choose one value per selector.

| Selector | Default | Alternative |
|---|---|---|
| `controller` | `atom-lite` | `atom-s3-lite` |
| `reader` | `rc522` (RFID, 0x28) | `st25r` ([NFC Universal ST25R3916](https://docs.m5stack.com/en/unit/Unit_NFC), 0x50) |

For example, from the repository root, validate and flash an ATOM S3 Lite with the NFC Universal Unit over USB.

```sh
esphome -s controller atom-s3-lite -s reader st25r config non-iron-tagreader.factory.yaml
esphome -s controller atom-s3-lite -s reader st25r run non-iron-tagreader.factory.yaml
```

Omit both overrides for the original hardware. Authorize Bluetooth provisioning with the front button. The original pair retains upstream updates and dashboard import. Other pairs automatically select their own release manifest from this fork once published. They omit upstream dashboard import because it would revert to the default hardware. Use the local configuration below for ESPHome management.

## Customize

Save this example alongside the packages and set the Wi-Fi secrets in `secrets.yaml`. The original package filename remains compatible with existing includes. Both selectors are optional.

```yaml
substitutions:
  controller: atom-s3-lite
  reader: st25r
  name: hall-reader
  friendly_name: Hall Reader

packages:
  core: !include non-iron-tagreader-atom-lite.yaml

wifi:
  ssid: !secret wifi_ssid
  password: !secret wifi_password
```

## Reader behavior and checks

Both readers use 100 kHz I²C, a 13 ms timeout and 350 ms polling. The ST25R uses a [pinned driver](https://github.com/JohnMcLear/esphome_st25r/tree/1bebfd9fc16f5b2974dc0b0b4ba14edf1f3051a9) with automatic antenna tuning off, following [modem7's integration](https://github.com/modem7/non-iron-tagreader-st25r). It reports removal after three missed scans. NFC Reader Health shows connectivity. NFC Field Strength shows raw amplitude as a percentage of full scale.

ST25R sends Home Assistant the first valid ID from a Home Assistant NDEF URL, decoding percent escapes. It falls back to the physical UID. RC522 and custom events always use the UID.

ST25R builds fetch `tagreader_nfc` from this repository’s `main` branch. Set `tagreader_component_repository` and `tagreader_component_ref` to use a fork or pin a commit. For local builds, add `tagreader_component_source: components` under `substitutions`.

In Home Assistant allow the ESPHome device to perform actions. Hold a tag in place and check for one native tag scan and one `tagScanned` action. Remove it and check for `tagRemoved` with the same UID, then rescan. Check the =Tag= sensor, Status, LED feedback and Action entity. The `esphome.tagreader` event keeps `magic`, `action` and `uid`. Button actions use an empty UID. Test `clickSingle`, `clickDouble`, `clickTriple`, `clickLong` and `clickHold` (click then hold), passive Bluetooth proxy and OTA on each pair.

# How to use it
- Discover your new TagReader with Home Assistant mobile app
- Open the Tags panel in Home Assistant. You can use the button below \
  [![Open your Home Assistant instance and show your tags.](https://my.home-assistant.io/badges/tags.svg)](https://my.home-assistant.io/redirect/tags/)
- Try scanning any NFC tag
- If you have a writable NTAG and want to also use phone scanning, just write the tagID back to the tag with HA mobile app and this yellow marked button \
  <img width="600" alt="562A0858-5E83-4A17-A422-88401FBECEEC_4_5005_c" src="https://github.com/user-attachments/assets/e3986ec5-b606-4bec-b0fc-bccd30383db2" /> \
  Home Assistant writes a link with tagID so it can be recognized by your phone and pushed to HA for processing.

For more information, check out the Home Assistant documentation for [tags](https://www.home-assistant.io/integrations/tag/).

<img width="1024" alt="4B0793FC-88F4-4ED7-94ED-9044D19C486D_1_102_o" src="https://github.com/user-attachments/assets/4d6b283a-419a-40f8-b3b6-560d2b305715" />

# NFC tag reader for HA options
- Adonno's tagreader https://github.com/adonno/tagreader
- TagTuner NFC music player https://luka6000.github.io/TagTuner/
- ha-usb-nfc https://github.com/Flaniel44/ha-usb-nfc
- Smart Vinyl Player for Home Assistant https://makerworld.com/pl/models/2918638-smart-vinyl-player-for-home-assistant
- Minilos: a device for intentional listening in the digital age https://coconauts.net/blog/2026/04/30/minilos/
- How I Built an NFC Movie Library for my Kids https://simplyexplained.com/blog/how-i-built-an-nfc-movie-library-for-my-kids/
- Tiny Tomes https://www.handsonkatie.com/articles/tiny-tomes
- RFID Record Player https://github.com/fatihak/RFID-Record-Player
- NFC Mini Record Player - Vinyl Tag Reader https://makerworld.com/pl/models/1980570-esp32-nfc-mini-record-player-vinyl-tag-reader
- NFC Spotify Player https://github.com/janjanmedinaaa/nfc-spotify-player

Feel free to contribute updates for other available DIY projects.

# Disclaimer
All of this is my personal hobby project, available for free download and personal use. If you’d like to support me with a coffee, beer, filament, or electronic parts, feel free to use [paypal.me/lukagra](https://paypal.me/lukagra) or [ko-fi.com/lukagra](https://ko-fi.com/lukagra)

Links to parts listed above are affiliate links, which allow me to earn a small commission from your purchase. Thank you! 🙏

This work, including yaml files, 3d models and documentation, is licensed under \
[Creative Commons (4.0 International License) Attribution—Noncommercial—Share Alike \
<img width="100" src="https://mirrors.creativecommons.org/presskit/buttons/88x31/png/by-nc-sa.png">](http://creativecommons.org/licenses/by-nc-sa/4.0/)

ESPHome components modifications are licensed under ESPHome [license](https://github.com/esphome/esphome?tab=License-1-ov-file#readme)
