# Folda: Automatic Laundry Folder

Folda is an Arduino-controlled machine that folds shirts and shorts at the push of a button. Three servo motors swing the panels of a plastic folding board in a programmed sequence, one sequence per garment type.

It was designed and built by a five-person team for ENGR 10 (Introduction to Engineering) at De Anza College, Fall 2026.

![Folda prototype: blue folding panels mounted on a pegboard, driven by servo motors through metal rods, with an Arduino and breadboard at the top](docs/images/prototype.jpg)

## Results

| Measure | Result |
| --- | --- |
| Average time per shirt, by hand | 10.1 s |
| Average time per shirt, Folda | 7.3 s (about 28% faster) |
| Medium shirts | Best fit |
| Large shirts | Fit |
| Small shirts | Did not fold properly; too short to reach across the panels |

## How it works

1. The user lays a garment on the board. The built-in LED is on when Folda is ready.
2. The user presses the shirt button or the shorts button.
3. The Arduino moves each panel out and back in order:
   - **Shirt:** left panel, right panel, then side panel
   - **Shorts:** left panel only
4. The panels return to their default positions, ready for the next item.

Each servo turns a metal rod that runs through the board's hinges. Custom 3D-printed parts connect the rods to the panels, and everything is mounted on a pegboard base.

## Hardware

- Arduino Nano-style board (V3.0) on a breadboard
- 3 servo motors
- 2 pushbuttons
- 4xAA battery holder
- Plastic folding board, 1/8 in metal rods, 3D-printed PLA and ABS parts, and a pegboard base

| Arduino pin | Connected to |
| --- | --- |
| D6 | Shorts button |
| D7 | Shirt button |
| D8 | Left panel servo |
| D9 | Side panel servo |
| D10 | Right panel servo |

See [docs/hardware.md](docs/hardware.md) for the parts list, servo positions, and assembly notes.

## Firmware

The sketch is in [`firmware/folda/folda.ino`](firmware/folda/folda.ino).

| Function | Purpose |
| --- | --- |
| `setup()` | Assigns pins, attaches the servos, and moves the panels to their default positions |
| `loop()` | Reads both buttons and starts the matching fold |
| `fold()` | Moves one servo to a start angle and then an end angle, waiting 1.5 s after each move |
| `foldShirt()` | Runs the three-panel shirt sequence |
| `foldShort()` | Runs the one-panel shorts sequence |
| `resetServos()` | Returns any out-of-place panels to default and turns on the ready LED |

### Upload it

1. Open `firmware/folda/folda.ino` in the Arduino IDE.
2. Install the **Servo** library from the Library Manager if it is not already installed.
3. Select **Arduino Nano** as the board, then select your port.
4. Click **Upload**.
5. Open the Serial Monitor at 9600 baud. `setup done` confirms that the board started.

Keep hands clear of the panels at power-on, because they move to their default positions immediately.

## Known issues

- **Unprompted movement.** The machine sometimes runs without a button press after sitting idle. The team suspected loose breadboard wiring. Floating inputs are another possible cause: the button pins use `INPUT`, which needs an external pull-down resistor on each button.
- **No true button debouncing.** The `debounce` variable is a busy flag. It does not filter electrical noise, so a brief spike can start a fold.
- **Garbled button readout.** `"Shorts in: " + digitalRead(...)` offsets the text pointer instead of appending the value. The monitor shows `Shorts in: ` when the button is released and `horts in: ` when it is pressed.
- **Timing mismatch.** The delays in this version of the sketch add up to 9.0 s per shirt, which is longer than the 7.3 s test average. The tests may have used different delays or a different stopping point.
- **Small garments.** The gaps between panels are too wide for small shirts.

## Future work

- Debounce the buttons in software and use `INPUT_PULLUP` with buttons wired to ground
- Solder the connections and enclose the electronics
- Split the firmware into `.h` and `.cpp` modules with separate test code
- Use D-shaped holes in the printed parts to stop the rods from slipping
- Add a sensor or continuous mode so that each item does not need a button press
- Reduce the overall size and weight

## User research

The team surveyed 36 people before building:

- 82% found folding clothes inconvenient in some way
- 52% fold clothes every week
- 65% would pay $1 to $50 for the product

The price result led the team to choose low-cost parts.

## Team

| Member | Main contributions |
| --- | --- |
| **Darryl Rayray** | Arduino code lead, wiring and electronics, code testing, market survey |
| Erich Ly | Arduino code support, parts sourcing |
| Tyler Chamberlain | CAD design, 3D printing, project schedule |
| Sarah Chang | CAD design, research |
| Aung Hein | Market survey, presentation design, test documentation |

The whole team worked on assembly and testing. Instructor: Saied Rafati.
