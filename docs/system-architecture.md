# System Architecture

This document explains how the slideshow project is structured at runtime.

## Goal

Show photos from an SD card on the GIGA Display Shield in an endless loop, with touch input for manual advance.

## High-Level Design

The system is divided into four layers:

1. Input layer
2. Storage layer
3. Decode/render layer
4. Presentation loop

## Data Flow

```mermaid
flowchart LR
    SD[MH SD card module] --> FS[SD filesystem]
    FS --> SCAN[Folder scan]
    SCAN --> LIST[Sorted BMP list]
    LIST --> DECODE[BMP row decoder]
    DECODE --> DISP[GIGA Display Shield]
    TOUCH[Touch panel] --> EVENT[Next photo event]
    EVENT --> DECODE
    TIMER[Auto-advance timer] --> EVENT
```

## Core Responsibilities

### `setup()`

Boot-time initialization.

It starts:

- Serial output,
- the display,
- the touch controller,
- the SD card.

Then it scans the SD card and loads all supported photo paths.

### `collectPhotos()`

Recursively scans the SD card for `.bmp` files.

It builds the slideshow playlist in RAM and sorts it alphabetically.

### `showNextPhoto()`

Advances the playlist pointer and renders the next photo.

When the end of the list is reached, it wraps back to the first file.

### `drawBmpFromSd()`

Reads and renders one BMP image.

The function:

- validates the BMP header,
- computes a scale that preserves aspect ratio,
- centers the image on the 800x480 panel,
- streams each row from SD to the display.

### `loop()`

Runs the slideshow forever.

It checks for:

- a touch event,
- the automatic advance timer.

Either event triggers the next image.

## Storage Assumptions

The project assumes:

- photos are stored on an external SD card,
- the SD module is wired through SPI,
- the module is powered safely at 3.3V logic levels.

## Image Constraints

Supported input files must be:

- BMP only,
- 24-bit color,
- uncompressed,
- readable by the Arduino SD library.

## Memory Strategy

The sketch avoids loading the full image into RAM.

Instead it:

- reads one row at a time,
- allocates only the current row buffer,
- writes pixels directly to the display.

This keeps memory usage manageable on embedded hardware.

## Failure Behavior

If the SD card cannot be mounted, the sketch stops in a safe loop.

If no supported images exist, the sketch remains alive and continues waiting for files.

If a single image fails to decode, the sketch logs the error and moves on during the next slideshow attempt.
