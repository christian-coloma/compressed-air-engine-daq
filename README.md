# compressed-air-engine-daq
Teensy 4.1 data acquisition firmware for a compressed air engine (load cell, rotary encoder, etc.)

## Project Overview

> [!NOTE]
> **TODO:** General Overview, I'll add later...

## Hardware
- Teensy 4.1
- HX711 load cell amplifier + load cell
- Rotary encoder (2400 counts/rev)
- Pressure sensors
- Thermocouple sensor
- SD card

## Wiring
| Sensor      | Signal | Teensy Pin |
|-------------|--------|------------|
| HX711       | DT     | 31         |
| HX711       | CLK    | 32         |
| Encoder     | A      | 34         |
| Encoder     | B      | 35         |
| :                      ...        |
| :                      ...        |
| :                      ...        |

> [!NOTE]
> **TODO:** A LOT more to add, hopefully we can get a schematic

## Software Requirements

- [Arduino IDE](https://www.arduino.cc/en/software) with Teensy board support
- Libraries: HX711, Encoder, Adafruit_ADS1X15 (install steps below)

### 1. Add Teensy board support

1. In the Arduino IDE, open **File > Preferences** (or press `Ctrl + ,`).
2. Paste this link into **Additional boards manager URLs**:

   ```
   https://www.pjrc.com/teensy/package_teensy_index.json
   ```

3. Click **OK**.
4. Open **Tools > Board > Boards Manager**, search for `teensy`, and install it.
5. Select **Tools > Board > Teensy > Teensy 4.1**.

### 2. Install the libraries

1. Open **Sketch > Include Library > Manage Libraries** (or press `Ctrl + Shift + I`).
2. Search for and install each library:
   - `HX711` by Rob Tillaart
   - `Encoder` by Paul Stoffregen
   - `Adafruit_ADS1X15` by Adafruit
   - `Wire` by Arduino is built in with Teensy Board support
3. When prompted to install dependencies (**Adafruit BusIO**), click **Install all**.

### 3. Verify the setup

1. Plug in the Teensy with a USB **data** cable.
2. Open a sketch from this repo (for example `scale/scale.ino`).
3. Check **Tools > Board** is **Teensy 4.1** and **Tools > Port** shows your Teensy.
4. Click **Upload** (the right arrow). If the Teensy Loader window appears, press the button on the board if it doesn't upload by itself.
5. Open **Tools > Serial Monitor** (`Ctrl + Shift + M`).
6. You should see sensor readings printing. If the Serial Monitor shows a baud rate dropdown, set it to **9600**.

> [!TIP]
> Blank monitor? Make sure a sketch is uploaded, the correct port is selected, and the cable carries data. "HX711 not ready" means a wiring or power problem.

## Repository Structure
- `/scale`: load cell test sketch
- `/encoder`: encoder test sketch
- `/pressure_ads1115`: pressure transducer sketch
- `/combined_daq`: full firmware (when ready)
- `/docs`: wiring diagrams, notes
  
> [!NOTE]
> In the future `/data` for csv examples of engines, `/calibration` for calibration logs, and `/hardware` for CAD files, parts, and pinout charts. 

## Getting Started
1. Clone the repo
2. Install the libraries above
3. Open the sketch, select **Teensy 4.1** as the board
4. Upload and open the Serial Monitor at **9600 baud**

## Calibration
**Load cell:** Reading is `(raw - offset) / scale_factor`

Current values: offset = 117455, scale factor = 205.

Steps: remove all weight and record the offset, place a known weight,
then compute the scale factor.

> [!NOTE]
> **TODO:** Calibration code needs to be rewritten to get offset every time as well as scale factor

**Encoder:** Output is position divided by 2400, giving revolutions.

> Time and date of last calibration here: hh:mm (AM/PM) mm/dd/yy 

## Data Output

> [!NOTE]
> **TODO:** Describe the format (units, columns, sample rate) and where data is saved (Serial, SD card, etc.).

## Version History / Test Log

| Version | Date       | Author | Changes                              | Calibration                  | Tested?                |
|---------|------------|--------|--------------------------------------|------------------------------|------------------------|
| v0.x    | yyyy-mm-dd | Name   | Changes from previous version        | offset, scale, etc.          | Bench/Engine/Not Yet   |
|         |            |        |                                      |                              |                        |

## Team

> [!NOTE]
> **TODO:** Add names and mention other roles once more hardware is covered.

## Known Issues / To Do Checklist

### Done
- [x] Make a README

### Needed for v0.1
- [ ] Create the repo folders (`/scale`, `/encoder`, `/docs`) and upload the existing sketches
- [ ] Add the ADS1115 pressure transducer sketch and list it under Repository Structure
- [ ] Add `Serial.println("DAQ firmware v0.1");` to each sketch's `setup()`
- [ ] Confirm every sketch compiles and runs on the Teensy 4.1
- [ ] Have somebody clone the repo and compile a sketch on a separate computer
- [ ] Add the v0.1 row to the Version History table
- [ ] Add wiring photos to `/docs` and fill in the missing Wiring rows
- [ ] (Last) Fix any README syntax issues

### Next (v0.2 and beyond)
- [ ] Rewrite calibration code to measure the offset every time, as well as the scale factor
- [ ] Combine scale, encoder, and pressure sketches into one sketch (`/combined_daq`)
- [ ] Add timestamps to data
- [ ] Print combined sensor data as CSV over Serial
- [ ] Define the data format (units, columns, sample rate) and fill in Data Output
- [ ] Log CSV data to the SD card with a new file for each run
- [ ] Document the CSV columns and units in Data Output
- [ ] Write the Project Overview and Team sections
- [ ] Add a schematic or wiring diagram

### Known Issues
- Load cell offset (117455) is hardcoded, so readings drift if the setup changes, rewrite calibration code or try scale.tare() again
- Sketches run separately, so no single run records all sensors together
