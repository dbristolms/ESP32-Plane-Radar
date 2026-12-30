# Plane Radar

<img width="800" height="450" alt="plane-radar" src="https://github.com/user-attachments/assets/716d0992-dab8-47ba-8f1a-2aec7f607419" />

**3D printed case (STL + assembly):** [MakerWorld](https://makerworld.com/en/models/2872376-esp32-plane-radar-live-ads-b-on-a-round-display#profileId-3207083) · **Firmware:** [Releases](../../releases)

Firmware for an **ESP32-C3 Super Mini** with a **1.28″ round GC9A01** display, or the integrated **Waveshare ESP32-S3-Touch-LCD-1.28** (both 240×240). Shows a circular **ADS-B radar** around your configured location, with flight routes, detailed aircraft models, local weather/time, browser settings, and authenticated OTA updates.

## What it does

1. **Wi‑Fi setup** (if needed) — captive portal on AP **`PlaneRadar-Setup`**
2. **Radar** — live aircraft from [adsb.fi](https://opendata.adsb.fi/) on a sonar-style grid
3. **Useful labels** — route (for example `BOS-IND`), detailed aircraft model, and altitude
4. **Readable footer** — current conditions, temperature, humidity, local time, and date

After Wi‑Fi is saved, the device reconnects automatically; the radar runs in the main loop with periodic ADS-B updates (~3 s).

## Controls

BOOT is active LOW: **GPIO 9** on the Super Mini, **GPIO 0** on the Waveshare.

| Action | Effect |
|--------|--------|
| **Short tap** | Cycle range preset (5 → 10 → 15 → 25 km) |
| **Hold 3 s** | Factory-reset Wi‑Fi, location, units, display settings, and OTA password; reboot into setup portal |

During setup you can also hold BOOT at power-on to force a credential reset (same as the long press).

On the Waveshare, **tap anywhere on the radar screen** to cycle range.
Touch presses and releases are debounced for 40 ms; holding a finger down
cycles only once and never factory-resets the device. Touch is ignored while
the radar is hidden or an OTA update is in progress. As with BOOT, synchronous
network requests can temporarily delay touch polling or miss a brief tap.

## Wi‑Fi setup portal

**Guides:** [Quick start (PDF)](docs/quick-start-guide.pdf) or
[browser/print version](docs/quick-start-guide.html) for Wi-Fi setup; see the
[User Operations Guide (PDF)](docs/user-operations-guide.pdf) or
[browser/print version](docs/user-operations-guide.html) for controls, settings,
quiet hours, radar display, firmware updates, and troubleshooting.

**First-time setup** (no saved Wi‑Fi):

1. Connect to **`PlaneRadar-Setup`**
2. Open **`http://plane-radar.local`** (preferred) or **`http://192.168.4.1`** — both are shown on the yellow setup screen; captive portal may open automatically
3. Set home Wi‑Fi, then save

**Reconfigure anytime** (after the device is on your network):

1. Open **`http://plane-radar.local`** or **`http://<device-ip>`** (e.g. from your router or serial log at boot)
2. Choose **Setup**
3. Change coordinates, display options, units, or OTA password; save

The same portal runs on the setup AP and on the device’s LAN IP while connected to Wi‑Fi. mDNS hostname is `plane-radar` → **plane-radar.local** (`kPortalHostname` in `config.h`). Some clients resolve `.local` slowly; use the IP if needed.

Open **Info** to see the installed **Firmware version** at the top of the device details (JavaScript must be enabled).

Every portal page includes a **Back to main menu** link, including settings-save
and firmware-upload results. WiFiManager pages require JavaScript for this link.
After a restart, wait for the device to reconnect before using it.

Changing coordinates no longer requires a credential reset. Latitude must be
between -90 and 90, and longitude between -180 and 180. Invalid coordinates
prevent the settings form from being saved. A valid position is saved to NVS
and used by the next aircraft/weather refresh.

**Custom fields** (stored in NVS):

Application defaults use miles, Fahrenheit, airport runways, weather and clock,
and a 24-hour clock. These defaults apply when no saved preference exists or
after a factory reset; existing saved settings take precedence.

| Field | Purpose |
|-------|---------|
| **Latitude / Longitude** | Radar center and ADS-B query position (defaults in `config.h` until set) |
| **Display distances in miles** | Ring scale label in **mi** instead of **km** (e.g. `6mi` vs `10km`) |
| **Show airport runways** | Major-airport runway overlay on the radar (off to hide) |
| **Show weather and clock** | Enables/disables the complete bottom footer |
| **Show current weather** | Shows current condition, temperature, and humidity |
| **Temperature in Fahrenheit** | Uses °F instead of °C |
| **Use 24-hour clock** | Uses 24-hour instead of compact 12-hour time |
| **Alternate route and flight number** | Switches between the route and transmitted callsign after each successful ADS-B update; unchecked by default |
| **Hide aircraft labels above count** | Hide all aircraft text when the total tracked aircraft count exceeds this number (1–64); 0 or blank disables decluttering (default) |
| **Radar text size (%)** | Scales radar labels and footer text from 80–130%; default is 110% |
| **Enable quiet hours (screen off)** | Turns off the screen and pauses radar updates during the scheduled interval; disabled by default |
| **Screen off at / Screen on at** | Local 24-hour `HH:MM` times; defaults to `23:00` and `08:00` |
| **OTA password** | Password for firmware uploads; username is `admin` |

After a reset, the device reboots and shows the setup screen immediately (no “Connecting” loop on stale credentials).

## Radar display

### Grid

- Dark blue background, subdued green rings and crosshairs
- White **N / S / E / W** at the bezel; range label on the **east** spoke (ring 3 = ¾ of outer radius)
- White center dot
- Aircraft and runway positions share latitude-adjusted east/west distances, so the radar scale stays consistent away from the equator.

Layout and colors: `include/ui/radar_theme.h`.

### Range presets

| Ring 3 label | Outer radius (aircraft scale) |
|------------|-------------------------------|
| 5 km / 3 mi | ~6.7 km (startup default) |
| 10 km / 6 mi | ~13.3 km |
| 15 km / 9 mi | ~20 km |
| 25 km / 16 mi | ~33.3 km |

The closest preset is selected on every boot. The miles/km choice persists across
reboots (`planeradar` NVS namespace).

### Runways

- Major airports from OurAirports (`large_airport`); all open runway strips in range (helipads excluded)
- Teal runway lines with one ICAO label per airport (e.g. `KJFK`); toggle in the Wi‑Fi setup portal
- Update the embedded list: `python3 scripts/build_large_airports.py`

### Aircraft

- **Inside the outer ring** — red heading triangle, magenta speed vector (clipped at the ring), route / detailed type / altitude tags
- **Outside the ring** (still within ADS-B fetch) — small **red dot on the screen rim** at the correct bearing (direction cue; not distance-accurate past the ring)
- **Tags** — placed toward the **center**: west (left) → tag on the **right** of the symbol; east (right) → tag on the **left**
- **Optional decluttering** — above the configured count of tracked aircraft, hide aircraft tags while retaining triangles, vectors, and beyond-ring dots. Tags return when the count falls to the threshold or below.
- **Route fallback** — the callsign is shown until route data arrives, and remains the fallback when no route is known
- **Optional alternating labels** — enable **Alternate route and flight number** in Setup to switch the first tag line after each successful ADS-B update. Weather, enrichment, and other redraws do not switch it, nor do failed fetches. When unchecked, the route stays visible; unknown routes always fall back to the callsign. Aircraft type and altitude are unchanged.
- **Detailed type** — aircraft data is compacted for the display (for example `Boeing 737-800` → `B737-800`)
- **Brief feed gaps** — aircraft are matched by hex identifier and kept at their last reported position for up to **60 seconds** without a fresh position. A new report updates the existing target instead of duplicating it. Old targets expire even during fetch failures; explicit ground reports remove hidden ground aircraft immediately. Changing the radar center or range clears retained targets on the next fetch.

As range decreases (or aircraft approach), targets move inward; beyond-ring dots become full symbols when they cross the outer ring.

ADS-B requests wait at least three seconds after each completed attempt,
including failures. Weather and route lookups get a turn between requests,
so slow ADS-B responses cannot continuously monopolize the update loop.
Network requests remain synchronous and can still temporarily delay controls.

Origin/destination is not transmitted in ADS-B messages. The firmware enriches each active callsign through [ADSBDB](https://www.adsbdb.com/), rate-limits lookups, and caches successful results for six hours (misses for ten minutes). It first requests aircraft and route together, then retries the callsign-only endpoint when ADSBDB does not recognize the aircraft hex code. Route databases are based on known/scheduled callsigns, so private, repositioning, diverted, or recently changed flights may still have no route or an imperfect match.

If the radar and clock appear but no aircraft are visible:

- Check the saved latitude/longitude in **Setup**, then tap BOOT briefly to try a larger range. Ground aircraft are hidden by default.
- Connect USB and monitor serial output at **115200 baud**. `adsb: 0 reports, 0 tracked aircraft` means there are no usable airborne positions, including retained targets; `adsb: HTTP ...` or `adsb: JSON parse error: ...` indicates a fetch failure.
- ADS-B and route requests use HTTP/1.0 so the polled response reader receives JSON without HTTP chunk framing. Older firmware using HTTP/1.1 can fail to parse chunked responses even while weather and the clock work.

### Weather and time

The bottom overlay uses the radar coordinates. Current conditions come from [Open-Meteo](https://open-meteo.com/) every 15 minutes; its location timezone offset and NTP provide the clock. The two rows use plain-language conditions and label relative humidity (`RH`):

```text
OVERCAST 82F RH100%
21:45 25 JUL
```

Disable just the weather row or the complete footer in **Setup**. Radar and
footer text defaults to 110% and can be adjusted from 80–130% in the same page.

### Quiet hours

In **Setup**, check **Enable quiet hours (screen off)** and enter the screen-off
and screen-on times in 24-hour `HH:MM` format. For example, `23:00` to `08:00`
keeps the screen off from 11 PM until 8 AM, including across midnight.
The start is inclusive and the end is exclusive; matching times mean no quiet
hours. Settings survive a reboot and are cleared by a factory reset.

The device stays powered on: the display sleeps, radar fetching and rendering
pause, and short BOOT/touch taps do not wake it. Wi-Fi, browser configuration,
OTA, and the BOOT factory-reset hold remain available. Disable quiet hours in
Setup to wake the screen immediately; otherwise it wakes and resumes radar
updates at the end time.

Scheduling uses the same local time at the radar coordinates as the footer,
even when the footer is hidden. After boot, the screen stays on until the clock
and location timezone offset are available. Weather/timezone refreshes continue
during quiet hours; an already synchronized clock keeps the schedule working
through a Wi-Fi outage. Synchronous network requests can briefly delay schedule
transitions.

On the Waveshare, quiet hours also turn the backlight off. With the Super Mini's
existing wiring, the display is blanked and put to sleep, but an always-powered
backlight can still glow; no additional wiring is required.

### ADS-B

- Source: `https://opendata.adsb.fi/api/v3/`
- Route and aircraft enrichment: `https://api.adsbdb.com/v0/`
- Fetch radius: `ui::radar::fetchRadiusKm()` — scales with the active preset to roughly the screen edge (so rim dots have data)
- Poll interval: `kAdsbFetchIntervalMs` (3 s) in `config.h`
- Ground aircraft hidden by default (`kAdsbShowGroundAircraft`)

The device sends the configured coordinates to adsb.fi and Open-Meteo, and sends active callsign/Mode-S identifiers to ADSBDB.

## Configuration

Edit **`include/config.h`** for hardware and behavior:

| Area | Keys / notes |
|------|----------------|
| Portal | `kPortalApName`, `kPortalIp`, `kPortalHostname` / `kPortalHostUrl` (mDNS; needs `-DWM_MDNS` in `platformio.ini`) |
| Wi‑Fi timing | connect attempts, reconnect grace, portal timeout (`0` = no timeout) |
| BOOT | `kBootPin`, `kBootResetHoldMs`, `kBootTapMinMs` |
| Display SPI | pins, `kDisplayInvert`, `kDisplayRgbOrder`, `kDisplaySpiWriteHz` |
| Default location | `kDefaultRadarLat`, `kDefaultRadarLon` (until portal overrides) |
| ADS-B | `kAdsbFetchIntervalMs`, `kAdsbShowGroundAircraft` |
| Flight enrichment | lookup interval, timeout, and cache durations |
| Weather | endpoint, request timeout, and refresh interval |
| Defaults | initial OTA credentials |

Range presets: `include/ui/radar_range.h` (`kRangePresets`).

## Project layout

```
include/
  config.h
  hardware/
    lgfx_config.hpp
    display.h
    display_font.h
  data/
    large_airports.h
  ui/
    radar_theme.h
    radar_range.h
    radar_display.h
    runway_overlay.h
    status_screens.h
  services/
    wifi_setup.h
    radar_location.h
    adsb_client.h
    display_settings.h
    ota_update.h
    weather_time.h
data/
  ui_font.vlw              — embedded smooth UI font (Noto Sans Bold)
scripts/
  build_large_airports.py
src/
  main.cpp
  data/
    large_airports_data.cpp
  hardware/
  ui/
  services/
```

## Wiring (GC9A01 ↔ ESP32-C3 Super Mini)

| Generic display | Adafruit #6178 labels (option) | ESP32-C3 |
|-----------------|-------------------------------|----------|
| VCC | Vin / V+ | 3V3 |
| GND | Gnd / G | GND |
| RST | RST | GPIO **0** |
| CS | TFTCS / TCS | GPIO **1** |
| DC | DC | GPIO **10** |
| SDA (MOSI) | MOSI | GPIO **3** |
| SCL (SCLK) | SCK | GPIO **4** |

For the [Adafruit GC9A01A #6178](https://www.adafruit.com/product/6178),
use **Vin / V+** for power, not **3Vo / 3V** (a regulator output).
Leave **BL / Lite** disconnected for the default backlight-on behavior, and
leave **MISO** and **CC / SDCS** disconnected; this firmware does not use microSD.
See the [Adafruit labeling option](docs/wiring.md#adafruit-gc9a01a-6178-labeling-option)
for details and the manufacturer's pinout reference.

**BOOT is not a display connection.** The ESP32-C3 Super Mini's onboard BOOT
button is already connected to ESP32 GPIO **9**. No external wire is needed;
do not connect BOOT to the GC9A01 / GC9A01A display.

See the [illustrated wiring guide](docs/wiring.md) for diagrams, hardware reference
photos, and checks before powering on, including a separate
[GC9A01A wiring diagram](docs/wiring-gc9a01a.svg). The documentation images live in
`docs/images/`, separate from firmware assets in `data/`.

## Build

The default target remains the ESP32-C3 Super Mini:

```bash
pio run -e supermini -t upload
pio device monitor -e supermini
```

- PlatformIO env: **`supermini`**
- Serial: **115200** baud
- USB CDC on boot enabled in `platformio.ini` for the Super Mini

### Waveshare ESP32-S3-Touch-LCD-1.28

Supported model: [Amazon B0CSFPQDQB](https://www.amazon.com/dp/B0CSFPQDQB),
the **touch** version with ESP32-S3R2, 16 MB flash, 2 MB PSRAM,
GC9A01A LCD and CST816S capacitive touch controller. The
[manufacturer pinout and specifications](https://www.waveshare.com/wiki/ESP32-S3-Touch-LCD-1.28)
are the hardware reference. The non-touch ESP32-S3-LCD-1.28 has different
reset/backlight pins and is **not** supported by this target.

No external display wiring is needed. Connect the board's USB-C port:

```bash
pio run -e waveshare_s3_touch -t upload
pio device monitor -e waveshare_s3_touch
```

| Onboard signal | ESP32-S3 GPIO |
|----------------|---------------|
| LCD RST / CS / DC | 14 / 9 / 8 |
| LCD MOSI / SCLK / backlight | 11 / 10 / 2 |
| Touch SDA / SCL (I2C address `0x15`) | 6 / 7 |
| Touch INT / RST | 5 / 13 |
| BOOT | 0 |

The USB-C port uses the **CH343P USB-to-UART bridge**; serial runs at
115200 baud with native USB CDC disabled. Install the CH343 driver if your
OS does not expose a serial port. If automatic upload fails, hold BOOT,
tap RESET, then release BOOT and retry.

The target enables quad-SPI PSRAM and 16 MB flash. It intentionally reuses
the existing partition table in the first 4 MB, including the two 1.75 MB
OTA application slots; the remaining flash is unallocated. IMU, battery
monitoring, and whole-device sleep controls are not implemented.
The linked Super Mini enclosure is not guaranteed to fit this integrated board.

Each PlatformIO firmware build increments the **major.minor.patch** version in
`firmware_version.txt` and embeds it in the image. The baseline is **1.0.0**;
the next build is **1.0.1**. Builds default to a patch bump for small changes.
When the patch would exceed 9, the minor increases and patch resets to 0
(**1.0.9 → 1.1.0**). Significant changes can explicitly request a minor bump;
major changes can request a major bump. Both reset the lower components.

Select the change level for a build in PowerShell (omit the variable for patch):

```powershell
$env:FIRMWARE_VERSION_BUMP = "minor" # or "major" / "patch"
try { pio run -e supermini } finally { Remove-Item Env:\FIRMWARE_VERSION_BUMP }
```

Keep `firmware_version.txt` when sharing or moving the project;
cleaning `.pio` does not reset it. Separate checkouts have separate counters.
Failed build attempts can consume a number. Cleaning or IDE metadata generation
does not increment it; rebuilding or building the merge/upload target does.
Uploading an existing `.bin` over Wi-Fi preserves that image's version.

Build-version checks: `python -m unittest discover -s scripts -p "test_*.py"`.

### Web-flashable release image

Single `.bin` for [esptool-js](https://espressif.github.io/esptool-js/) and similar tools (ESP32-C3, 4 MB, flash at **0x0**):

```bash
chmod +x scripts/merge-firmware.sh   # once
./scripts/merge-firmware.sh
```

Writes `release/plane-radar-merged.bin`. Skip rebuild if firmware is already built:

```bash
./scripts/merge-firmware.sh --no-build
```

Or via PlatformIO only (output: `.pio/build/supermini/firmware-merged.bin`):

```bash
pio run -e supermini
pio run -t merge -e supermini
```

For the Waveshare, use `pio run -t merge -e waveshare_s3_touch`.
Its merged image is `.pio/build/waveshare_s3_touch/firmware-merged.bin`;
select **ESP32-S3 / 16 MB** in your USB flasher and flash at **0x0**.
The shell merge helper above remains Super Mini-only.

Put the board in download mode (hold **BOOT**, tap **RESET**), then flash with Chrome/Edge over USB.

### OTA firmware updates

The firmware uses two 1.75 MB application slots. After the OTA-capable partition table is installed, updates can be uploaded without USB:

1. Open `http://plane-radar.local`
2. Choose **Firmware update**
3. Sign in with username `admin` and your configured OTA password
4. Upload the release file ending in **`-ota.bin`** (or PlatformIO's `.pio/build/supermini/firmware.bin`)
5. Keep power connected while the device writes flash and restarts

For Waveshare OTA, upload `.pio/build/waveshare_s3_touch/firmware.bin`
or the release asset `plane-radar-waveshare_s3_touch-<version>-ota.bin`.
Always choose firmware for your board; Super Mini release assets retain
their original names.

If an upload is interrupted, the partial update is cancelled and normal radar
processing resumes on the existing firmware. Open **Firmware update** again to retry.

The initial password is **`plane-radar`**. Change it under **Setup** before using the device on a shared network.

> **One-time migration:** firmware built with the old single-app partition cannot install this new partition table through app-only OTA. Flash the new **`-full.bin`**/merged image over USB once. Every later update can use the OTA image.

Never upload the merged/full image to the OTA form; it contains the bootloader and partition table and is only for flashing at offset `0x0`.

### CI and releases (GitHub Actions)

| Workflow | When | Output |
|----------|------|--------|
| [Build](.github/workflows/build.yml) | Push / PR to `main` | Artifacts `plane-radar-supermini` and `plane-radar-waveshare_s3_touch` (merged + split `.bin` files, ~90 days) |
| [Release](.github/workflows/release.yml) | Git tag `v*` (e.g. `v1.0.0`) | GitHub Release `-full.bin` and `-ota.bin` assets for both boards + checksums |

To ship a version users can download:

```bash
git tag v1.0.0
git push origin v1.0.0
```

The release workflow attaches both images. Use `-full.bin` at offset `0x0` for first install/recovery and `-ota.bin` in the device's authenticated firmware page.

## Dependencies

- [LovyanGFX](https://github.com/lovyan03/LovyanGFX)
- [WiFiManager](https://github.com/tzapu/WiFiManager)
- [ArduinoJson](https://github.com/bblanchon/ArduinoJson)

Runtime data services:

- [adsb.fi](https://opendata.adsb.fi/) — nearby aircraft
- [ADSBDB](https://www.adsbdb.com/) — route and detailed aircraft data
- [Open-Meteo](https://open-meteo.com/) — current weather and local timezone offset
