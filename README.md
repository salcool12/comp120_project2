# comp120-capu-project2

# Simon Says – Arduino Memory Game

COMP 120 – Project 2

**Group members:** Attila, Saular, Tyler

## Project Overview

Simon Says is a memory game built with an Arduino Uno. The game flashes a random pattern on two LEDs, and the player repeats it with two buttons. Each correct round makes the pattern one step longer. A piezo buzzer plays sounds for the start of the game, correct rounds, mistakes and game over.

## How to Play

1. The buzzer plays an intro tune to start the game.
2. Watch the LEDs. Each light stays on for 250 ms.
3. Repeat the pattern with the buttons: left button for the left LED, right button for the right LED.
4. Get it right and you hear a success sound and move to the next level.
5. The game ends if you press the wrong button or take more than **3 seconds**.
6. Press either button to play again.

**Example:** If the pattern is `LLRLR`, press Left, Left, Right, Left, Right.

## Components

- Arduino Uno and breadboard
- 2 LEDs, each with a resistor
- 2 push buttons, each with a pull-up resistor
- 1 piezo buzzer
- Jumper wires

## Circuit

| Part | Arduino Pin |
|---|---|
| Left LED | 11 |
| Right LED | 12 |
| Left button | 7 |
| Right button | 6 |
| Piezo buzzer | 10 |

The buttons use pull-up resistors, so they read **LOW** when pressed.

### Tinkercad Simulation
<img width="1295" height="702" alt="image" src="https://github.com/user-attachments/assets/d35698d1-d96d-425c-9560-81637a3d969f" />


### Hardware Circuit

<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/b0d1283b-b34d-4bec-b890-3688cd09f08b" />


## How to Run

1. Build the circuit using the pin table above.
2. Open `simon_says.ino` in the Arduino IDE and upload it to the Arduino Uno.
3. Open the Serial Monitor at **9600 baud** to see the game output.

In Tinkercad, paste the code into the **Text** code editor and click **Start Simulation**.

## Sample Serial Monitor Output

```text
Level 2:
LED sequence: LR
You pressed: LR
Correct! Move to Level 3!

Level 3:
LED sequence: LRR
You pressed: LRL
Wrong! Game Over!
```

## Code Design

- **Functions:** The code is split into small functions that each do one job, such as `showSequence()`, `checkPlayer()`, `waitForPress()` and a separate function for each sound.
- **Array:** The pattern is stored in the `sequence` array (`1` = left, `0` = right). Each level adds one random step to the end.
- **Constants:** Pins and timings are named constants, like `LIGHT_ON_TIME` and `RESPONSE_TIME_LIMIT`.
- **No global variables:** The only globals are constants. Functions share data through parameters and return values.
- **`static`:** `sequence` and `level` are `static` inside `loop()`, so they keep their values between levels.
