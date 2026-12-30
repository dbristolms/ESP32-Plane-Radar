# Hardware Wiring Guide

For the ESP32-C3 Super Mini and a 1.28-inch GC9A01 SPI display (240 x 240).
These connections match the project's [hardware configuration](../include/config.h).

## Connections

| Display | ESP32-C3 Super Mini | Purpose |
|---------|--------------------|---------|
| VCC | 3V3 | 3.3 V power |
| GND | GND | Common ground |
| RST / RES | GPIO 0 | Display reset |
| CS | GPIO 1 | Chip select |
| DC | GPIO 10 | Data / command |
| SDA / MOSI / DIN | GPIO 3 | SPI data |
| SCL / SCLK / CLK | GPIO 4 | SPI clock |

BOOT is already connected onboard to GPIO 9; no extra button wiring is needed.

## Diagrams

![Logical ESP32-C3 to GC9A01 wiring](wiring-diagram.svg)

The logical diagram shows connections, not physical header positions.
Match the labels printed on your own boards.

[Open the photo-based wiring guide](wiring-photo-guide.svg) for wire endpoints
on the supplied hardware images. Downloaded locally, open the SVG directly in a
browser so its relative image references load. Some Markdown and hosted SVG
viewers block external image references. Keep the guide beside the `images/`
directory. Wire crossings are not connections; only marked endpoints connect.

### GC9A01A Display

For a GC9A01A SPI module exposing the signals in the connection table above,
use this diagram with the existing firmware pin assignments:

![Logical ESP32-C3 to GC9A01A wiring](wiring-gc9a01a.svg)

Match signal labels, not header positions; GC9A01A module layouts vary. This
diagram is for a display breakout module, not the bare controller. If your
module exposes BL, BLK, or LED, follow its documentation for backlight wiring;
the firmware does not configure a separate backlight GPIO.

### Adafruit GC9A01A #6178 Labeling Option

The [Adafruit #6178 display](https://www.adafruit.com/product/6178) uses the
following labels. These are alternative names for the same firmware signals;
no firmware pin changes are needed.

| Adafruit label | Generic display label | ESP32-C3 Super Mini |
|----------------|-----------------------|--------------------|
| Vin / V+ | VCC | 3V3 |
| Gnd / G | GND | GND |
| RST | RST / RES | GPIO 0 |
| TFTCS / TCS | CS | GPIO 1 |
| DC | DC | GPIO 10 |
| MOSI | SDA / MOSI / DIN | GPIO 3 |
| SCK | SCL / SCLK / CLK | GPIO 4 |

The [GC9A01A diagram](wiring-gc9a01a.svg) includes both labeling options.
Match printed labels, not physical header positions or EYESPI pin numbers.

- **3Vo / 3V** is the onboard regulator's **output**. Leave it disconnected;
  connect ESP32 3V3 to **Vin / V+**, the display's power input.
- **BL / Lite** is pulled high onboard, so leave it disconnected for an
  always-on backlight. No additional backlight wire or GPIO is required.
- **MISO** and **CC / SDCS** are for the microSD interface. Leave them
  disconnected for this firmware, which does not use microSD.
- BOOT remains an onboard ESP32 button on GPIO 9, not a display connection.
  Pin numbers in Adafruit's Arduino Uno example are not this project's GPIO
  assignments; use the table above.

Sources: Adafruit's [pinout guide](https://learn.adafruit.com/adafruit-1-28-240x240-round-tft-lcd/pinouts)
and [wiring examples](https://learn.adafruit.com/adafruit-1-28-240x240-round-tft-lcd/arduino)
(which also use the abbreviated label **TCS**).

## Before Powering On

1. Disconnect USB while wiring. Use short wires and inspect for solder bridges.
2. Power the ESP32 through USB. Connect display VCC (Adafruit Vin / V+) to 3V3,
   not 5V.
3. SDA and SCL on this display are SPI signals, not I2C. No MISO wire is required.
4. If your module has BL, BLK, or LED, check its documentation before connecting it.

## Hardware Reference Images

These are the supplied reference images, not firmware resources. The display
photo is preserved as supplied; the photo-based guide hides the helmet graphic.

### ESP32-C3 Super Mini Pinout

![ESP32-C3 Super Mini pinout](images/esp32-c3-super-mini-pinout.png)

### GC9A01 Display

![GC9A01 display module](images/gc9a01-display.png)

### Enclosure Assembly Reference

![Display and controller inside the open enclosure](images/assembled-enclosure.jpeg)

The enclosure photo is a reference, not proof of pin assignments; follow the
connection table and printed board labels.

Return to the [project README](../README.md) for setup, building, and flashing.