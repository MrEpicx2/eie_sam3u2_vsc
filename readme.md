# 5-Pin Bowling Scoring System

Embedded firmware that runs a simple 5-pin bowling scoring UI with a dot-matrix LCD and two push-buttons.

It renders a 10-frame scoreboard, lets the user select a ball score with Button 1, confirm with Button 0, and computes per-frame totals including strikes (15 pins in 1 ball), spares (15 in two balls), and the remaining score after 3 balls.

## Controls

+ Button 1 – cycle through the possible score options in 5-pin bowling: - , 2 … 9 , 10 , 11 , 12 , 13 , 15

+ Button 0 – confirm the highlighted score for the current ball

+ Strike (1 ball total = 15) shows "X"

+ Spare (two-ball total = 15 and first ball ≠ 15) shows "/"

+ After Frame 10 completes, press Button 0 to reset.

### LCD fonts/bitmaps

The bitmaps used in the UI are the `aau8Frame` and the `SmallFont` 10/11/12/13/15.

+ located in [lcd_bitmaps.c](https://github.com/MrEpicx2/eie_sam3u2_vsc/blob/Bowling/firmware_dotmatrix/drivers/lcd_bitmaps.c)

## What the code does

+ State machines in userapp.c:

  + UserApp1Initialize() – clears screen, draws frame grid (top/bottom rows), places labels “1–10”, and initializes drawing positions.

  + UserApp1RunActiveState() – calls current state.

  + UserApp1SM_Idle() – frames 1–9 logic, input handling, strike/spare detection, score rendering, cumulative frame totals.

  + Frame10State() – special handling for frame 10 (always 3 balls).

+ Score data structures

  + all_balls[10][3] – raw ball scores per frame.

  + frame_scores[10] – per-frame totals.

### UI and Rendering

+ Uses LcdLoadString() and LcdLoadBitmap() to draw:

  + Frames grid (aau8Frame)

  + Per-ball glyphs (X, /, digits)

  + Per-frame totals (top row frames 1–5, bottom row 6–10)

  + Fonts used: SmallFont10/11/12/13/15 via a small lookup to match glyph size.

+ Rendering helpers

  + DisplayBall() – writes digits or loads a the custom bitmap for 10, 11, 12, 13, 15.

  + DisplayFrameScore() – shows cumulative frame scores in the boxes.

### Scoring Rules Implemented

+ Strike: first ball of a frame = 15 → draw X, add next two balls as bonus to the frame.

+ Spare: first two balls sum to 15 (and first ball ≠ 15) → draw / on ball 2, add next one ball as bonus.

+ Frame 10: up to three balls with strike/spare handling.

+ SpareStrikeLogic() – applies bonus rules for spares and strikes (incl. double spare and strike logic).

## Known Issues

+ In Frame 10: “balls don’t show / frame score update” has intermittent bugs (see comments in userapp.c).

+ In early frames, the third ball of frame 1 might not render until the next frame updates (workaround: scores are re-drawn frequently).

## Setup

To install the necessary tools to compile the project see [setup.md](docs/setup.md)
To set up the VSCode development environment see [vscode.md](docs/vscode.md)

## Compiling reference

To compile the project

1. Open a new terminal
2. Run `./waf configure --board=<hardware>` replacing `<hardware>` with either `ASCII` or `DOT_MATRIX` depending on the board you have. This step should only need to be run once if successful.
3. Run `./waf build` to build or `./waf build -F` to build and flash the device.

python waf -?
python waf configure --board=ASCII
python waf configure --board=DOT_MATRIX
python waf build
python waf build -F
