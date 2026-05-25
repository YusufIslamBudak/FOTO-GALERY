# GIGA R1 WiFi Photo Gallery

This project turns an Arduino GIGA R1 WiFi plus the original GIGA Display Shield into an SD-card photo slideshow.

Touch the screen to advance to the next image. The slideshow also advances automatically, so the photo list keeps looping forever.

## Supported Format

The sketch currently supports 24-bit, uncompressed BMP files.

BMP is used because it is lightweight and practical on the GIGA platform:

- it does not need a heavy decoder,
- it can be streamed from SD row by row,
- it is simple to keep stable on embedded hardware.

## Folder Layout

Photos may live in the SD card root or in subfolders. The sketch scans folders recursively.

Example:

- /IMG_001.bmp
- /album1/photo_01.bmp
- /album1/photo_02.bmp
- /album2/trip_03.bmp

## Hardware

- Arduino GIGA R1 WiFi
- Arduino GIGA Display Shield
- MH SD card module

## Wiring Summary

The display shield should be mounted on the GIGA board.

The SD module uses SPI:

- VCC -> 3.3V
- GND -> GND
- SCK -> SPI SCK
- MOSI -> SPI MOSI
- MISO -> SPI MISO
- CS -> the `SD_CS_PIN` constant in src/main.cpp

Important notes:

- The GIGA uses 3.3V logic.
- Use a 3.3V-safe SD module or proper level shifting.
- If your SD module is wired to a different CS pin, change `SD_CS_PIN`.

## Runtime Flow

1. System boots.
2. Display and touch controller start.
3. SD card is mounted.
4. The sketch scans all folders for `.bmp` files.
5. File paths are sorted alphabetically.
6. The first photo is rendered.
7. A touch advances to the next photo.
8. An automatic timer also advances the slideshow.
9. After the last file, the list wraps back to the first file.

## Software Architecture

```mermaid
flowchart TD
    A[setup()] --> B[Display.begin()]
    A --> C[Touch.begin()]
    A --> D[SD.begin()]
    D --> E[recursive SD scan]
    E --> F[BMP file list]
    F --> G[alphabetical sort]
    G --> H[showNextPhoto()]
    H --> I[drawBmpFromSd()]
    I --> J[Display.beginDraw()]
    J --> K[read BMP row]
    K --> L[scale and center]
    L --> M[Display.set(x,y,r,g,b)]
    M --> N[Display.endDraw()]
    N --> O[loop()]
    O --> P[Touch.getTouchPoints()]
    P --> Q{touch?}
    Q -->|yes| H
    Q -->|no| R{timer expired?}
    R -->|yes| H
    R -->|no| O
```

## Components

### Display Layer

`Arduino_H7_Video` drives the GIGA Display Shield.

This layer:

- initializes the display,
- clears the screen,
- draws pixels from the BMP file.

### Touch Layer

`Arduino_GigaDisplayTouch` reads the shield touch controller.

In this sketch, touch is used as a next-photo trigger.

### SD Layer

The SD card is mounted with `SD.h`.

The code:

- opens the SD root folder,
- recursively walks through subfolders,
- stores every `.bmp` path in memory.

### Image Decoder

The BMP renderer reads the file header, validates the format, computes a fit-to-screen scale, then streams rows into the display.

The current decoder accepts only:

- 24-bit BMP,
- uncompressed BMP,
- normal or top-down BMP headers.

## Timing

The automatic slide interval is controlled by `AUTO_ADVANCE_MS` in src/main.cpp.

Default value: 6000 ms.

## Tunable Parameters

Edit these constants in src/main.cpp if needed:

- `SD_CS_PIN`
- `AUTO_ADVANCE_MS`
- `MAX_PHOTOS`
- `MAX_PATH_LENGTH`

## Build and Upload

From the project folder:

```bash
pio run
```

Upload:

```bash
pio run -t upload
```

Open the serial monitor:

```bash
pio device monitor -b 115200
```

## Troubleshooting

### SD card is not detected

- Check the CS pin.
- Check the SPI wiring.
- Make sure the module is 3.3V-safe.

### The screen works, but no photos appear

- The files must end with `.bmp`.
- They must be 24-bit uncompressed BMP files.
- Confirm the SD card actually contains images.

### Image looks wrong

- Re-export the image as a 24-bit uncompressed BMP.
- Try a different conversion tool.

### Touch does not advance photos

- Confirm the GIGA Display Shield is properly seated.
- Confirm the touch library is installed.
- Check the serial output for startup errors.

## Possible Next Enhancements

- JPEG support
- on-screen filename overlay
- previous-photo gesture
- per-folder album mode
- transition animations
- brightness control
