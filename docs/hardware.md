# Hardware

## Pin map

| Arduino pin | Name in code | Connected to | Mode |
| --- | --- | --- | --- |
| D6 | `buttonShortPin` | Shorts button | `INPUT`, pressed = `HIGH` |
| D7 | `buttonShirtPin` | Shirt button | `INPUT`, pressed = `HIGH` |
| D8 | `leftServoPin` | Left panel servo signal | Servo |
| D9 | `sideServoPin` | Side panel servo signal | Servo |
| D10 | `rightServoPin` | Right panel servo signal | Servo |
| Built-in LED | `LED_BUILTIN` | Ready light | `OUTPUT`, on = ready |

Because a press reads `HIGH`, each button must connect its pin to 5V and needs a pull-down resistor to ground.

If the servos run from a separate battery pack, its ground must be connected to the Arduino's ground.

## Servo positions

| Panel | Default | Folded |
| --- | --- | --- |
| Left | 0° | 135° |
| Right | 135° | 0° |
| Side | 135° | 0° |

## Parts list

Prices are the listed prices from the team's final report. Some are for a full pack, of which the build used only part.

| Item | Quantity | Listed price |
| --- | --- | --- |
| Servo motors | 3 | $14.00 |
| Pegboard | 1 | $13.46 |
| 1/8 in metal rod | 3 | $12.99 |
| Plastic folding board | 1 | $9.99 |
| 4xAA battery holder | 1 | $9.14 |
| Arduino V3.0 board | 1 | $8.99 |
| Double-sided adhesive | 1 ft | $8.98 |
| Breadboard | 1 | $8.00 |
| Poster board | 2 | $5.59 |
| PLA filament | 276,598 mm³ | $5.16 |
| AA batteries | 4 | $4.00 |
| Two-part epoxy | 1 | $3.50 |
| Pushbuttons | 2 | $1.00 |
| Jumper wires | 15 | $0.45 |
| ABS filament | 10,772 mm³ | $0.30 |
| Hot glue stick | 1 | $0.30 |
| Double-sided tape | 1 small piece | $0.01 |

## Assembly notes

- **Servo strength:** The team chose stronger servos to handle the torque, and they lifted the panels easily.
- **Rods:** The metal rods had to be cut to an exact size, and their smooth surface slipped inside the hinges. Adhesive held them in place. A D-shaped hole in the printed parts would grip better.
- **Panel spacing:** The panels had to be spaced apart for the mechanism to turn, which is why small garments do not fold well.
- **Wiring:** Connections use jumper wires on an open breadboard, so a bump can loosen them.
