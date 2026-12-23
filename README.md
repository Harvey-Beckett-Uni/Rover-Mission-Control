# Rover Mission Control

A small terminal game written in C. You plan a rover's whole route before it moves, then watch it drive across the map one step at a time. Dodge the rocks and collect every sample before the battery runs out.

```
ROVER MISSION CONTROL   Map 1

Plan     FFLFRFFGLFRFFFLFFG
Step     10 of 18
Battery  [=======-----] 14/24
Samples  1 of 2

  . . . # . . . S
  . # . . . . # .
  . . . # ^ . . .
  . # . . . . . .
  . . . # . . . .

Press Enter for the next step >
```

## Build and run

You need `gcc` and `make`. Open a terminal in the project folder, then:

| Command | What it does |
| --- | --- |
| `make` | Builds the game and the tests |
| `./game` | Starts the game |
| `make test` | Builds and runs the tests |
| `make clean` | Deletes the built programs |

## How to play

Pick a map, then type your route as one line of up to 40 letters. Capitals don't matter.

| Letter | Action |
| --- | --- |
| `F` | Move forward one square |
| `L` | Turn left |
| `R` | Turn right |
| `G` | Grab the sample you are on |

- Every letter uses 1 battery, even a grab that misses.
- `#` is a rock, `S` is a sample and the arrow is your rover.
- You win when you have every sample. Your score is the battery you have left.
- You fail if you hit a rock, leave the map, run out of battery or reach the end of your plan. The game tells you why, so you can fix the plan and try again.
- Winning a map unlocks the next one. There are three.
- Type `B` to go back from planning and `Q` to quit from the menu.

## Saving

Your unlocked maps and best scores are saved to `save.txt` in the folder you run the game from. If the file is missing or broken, the game says so and starts a new game. Delete it to start again.

## Files

| File | What it does |
| --- | --- |
| `main.c` | The main loop and states |
| `rover.c` `.h` | Moving, turning, grabbing and the win/lose rules |
| `maps.c` `.h` | The three maps |
| `input.c` `.h` | Reading and checking what gets typed |
| `display.c` `.h` | Everything that prints |
| `save.c` `.h` | Saving and loading |
| `tests.c` | The test program |

## Tests

`make test` runs 35 checks on the rover, missions, plans and saves. Each one prints the expected and actual result. They use their own save file, so your progress is safe.

## Known limitations

- There are only three maps and they are part of the code, so adding one means editing `maps.c`.
- You can't stop a mission part way through and go back to the menu. Ctrl+D closes the game.
- There is one save, so two players on the same computer would share it.
- `save.txt` is plain text, so you could edit it to unlock maps.
