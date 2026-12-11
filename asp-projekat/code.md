# ASP-Igrica (Game Project) - Code Documentation

## Project Overview

A C++ console-based game simulation project that uses Linear Congruential Generators (LCG) for random number generation. The game simulates a player moving on a grid, collecting coins based on probabilistic action generation.

---

## Project Structure

```
asp-projekat/
├── CMakeLists.txt          # Build configuration (CMake)
├── main.cpp                # Entry point - runs tests
├── application/            # Main application code
│   ├── App.h/cpp           # Application controller (menu loop)
│   ├── game/               # Game logic
│   │   ├── Game.h/cpp      # Main game simulation
│   │   ├── GameState.h/cpp # Game state management
│   │   ├── GameTypes.h/cpp # Type definitions, enums, probabilities
│   │   ├── Player.h/cpp    # Player behavior and actions
│   │   └── ...
│   ├── main-menu/          # Main menu UI
│   │   ├── MainMenu.h/cpp
│   │   └── ...
│   └── play-menu/          # Play/setup menu UI
│       ├── PlayMenu.h/cpp
│       └── ...
├── util/                   # Utility functions
│   ├── IVec2.h             # 2D integer vector struct
│   ├── Util.h/cpp          # Console I/O, input helpers
│   └── ...
├── lcg/                    # Random number generator
│   ├── LCG.h/cpp           # Linear Congruential Generator
│   └── ...
└── test/                   # Testing framework
    ├── ITest.h             # Test interface
    ├── Tests.h/cpp         # Test runner
    └── tests/
        ├── LCGTest.h/cpp   # LCG unit tests
        └── PlayerTest.h/cpp # Player unit tests
```

---

## File-by-File Documentation

### Entry Point

#### `main.cpp`
- **Purpose**: Program entry point
- **What it does**: Calls `Tests::run()` to execute all unit tests, then would call `App::start()` and `App::run()` for the actual game (currently commented out)
- **Key insight**: The game itself is currently disabled; only tests run by default

---

### Application Layer

#### `application/App.h` & `application/App.cpp`
- **Purpose**: Main application controller - manages the game loop and menu navigation
- **Key components**:
  - `App::running` (static bool): Global flag controlling whether the app is running
  - `App::is_running()`: Returns the running state
  - `App::start()`: Sets running to true
  - `App::stop()`: Sets running to false
  - `App::run()`: **The main game loop** - displays menus, handles user input, creates and runs games

- **How `run()` works**:
  1. Loops while `App::running` is true
  2. Prints the main menu via `MainMenu::print()`
  3. Gets user input (0-5) via `Util::take_numeric_input`
  4. Switch statement handles options:
     - **Exit (0)**: Calls `App::stop()` to end the loop
     - **Play (1)**: Shows play menu, gets `GameParams`, creates a `Game` object, calls `game->simulate()`, then pauses
     - **Save/Load/ContinueRewind/Analyze (2-5)**: Currently just print placeholder text
  5. Clears console after each iteration

- **Important bug note**: The `Game*` pointer is allocated with `new` but never deleted (memory leak). Also, the check `if (game == nullptr)` is always true on first iteration since it's initialized to `nullptr`, but the game object persists across loop iterations (which may or may not be intended).

---

### Game Logic

#### `application/game/GameTypes.h` & `application/game/GameTypes.cpp`
- **Purpose**: Core type definitions for the game

- **Key types**:
  - **`IVec2`**: 2D integer coordinate struct (defined in `util/IVec2.h`, aliased as `Coin` here)
  - **`Coin`**: Typedef for `IVec2` - coins are just positions
  - **`PlayerAction` enum**: `Up`, `Down`, `Right`, `Left`, `Stay`
  - **`GameProbabilities` struct**: Stores three probability values:
    - `repeat_action_probability`: Chance to repeat last action
    - `deactivation_probability`: Chance for active player to deactivate
    - `activation_probability`: Chance for inactive player to activate
  - **`PlayerThresholds`**: Static constants defining action probability thresholds:
    - `STAY = 0.4`, `LEFT = 0.55`, `RIGHT = 0.7`, `UP = 0.85`, `DOWN = 0.85`
    - These create a weighted distribution where Stay is most likely, then Left/Right, then Up/Down
  - **`action_to_char()`**: Converts `PlayerAction` to a character ('U', 'D', 'L', 'R', '.')

---

#### `application/game/Player.h` & `application/game/Player.cpp`
- **Purpose**: Represents the player - position, coins, activation state, and action generation

- **Member variables**:
  - `pos` (IVec2): Current position on the grid
  - `coins` (uint64_t): Number of coins collected
  - `active` (bool): Whether the player is currently "active" (can move)
  - `prev_action` (PlayerAction): The last action taken
  - `rng` (LCG): Player's personal random number generator

- **Key functions**:
  - **Constructor**: Initializes position to (0,0), coins to 0, active to false, prev_action to Stay, and seeds the LCG
  - **`generate_action(probabilities)`**: **Core AI logic** - generates the next action based on probabilities:
    1. If **active**:
       - Roll for deactivation; if successful, set inactive and return Stay
       - Roll for repeat; if successful, return prev_action
       - Otherwise, roll for action type using `PlayerThresholds` ranges
    2. If **inactive**:
       - Roll for activation; set active if successful
       - Always return Stay while inactive
  - **`record_action(action)`**: Stores the action as prev_action
  - **`add_coin()`**: Increments coin count
  - **Movement**: `move_up/down/left/right` modify position by ±1

- **Activation mechanic**: Players start inactive. They must "activate" before they can move. While inactive, they always return Stay. This creates periods of inactivity in the simulation.

---

#### `application/game/GameState.h` & `application/game/GameState.cpp`
- **Purpose**: Manages the overall game state - player, coin, RNG, and action history

- **Member variables**:
  - `player` (Player): The player object
  - `game_rng` (LCG): Game's random number generator (for coin spawning)
  - `coin` (Coin/IVec2): Current coin position
  - `coin_exists` (bool): Whether a coin is currently on the board
  - `actions` (char*): Dynamic array storing action history as characters

- **Key functions**:
  - **Constructor**: Initializes player with player_seed, game_rng with game_seed, coin at (0,0), coin_exists false, actions nullptr
  - **Destructor**: `delete[] actions` to free memory
  - **`init_player_pos(size)`**: Sets player to center of board (size/2, size/2)
  - **`init_actions(frame_count)`**: Allocates char array for action history (releases old one first)
  - **`generate_coin_pos(size)`**: Uses `game_rng.next_range()` to pick random (x,y) within bounds
  - **`spawn_coin(size)`**: Generates new coin position and sets coin_exists to true (but has a bug - see below)
  - **`record_action(action, frame)`**: Stores action character in actions array at index (frame-1)
  - **`remove_coin()`**: Sets coin_exists to false

- **Bug alert**: `spawn_coin()` checks `if (!coin_exists) return;` but this means it only spawns if a coin DOESN'T exist. The logic seems inverted - it should spawn when there's NO coin, but the early return prevents spawning when coin_exists is false. This is likely a logic error.

---

#### `application/game/Game.h` & `application/game/Game.cpp`
- **Purpose**: Main game class - orchestrates the simulation

- **`GameParams` struct** (defined in Game.h):
  - `size`: Board dimension (M x M grid)
  - `frame_count`: Number of frames to simulate (N)
  - `game_generator_seed`: Seed for game RNG (coin spawning)
  - `player_generator_seed`: Seed for player RNG (actions)
  - `probabilities`: GameProbabilities struct
  - `starting_frame`: Frame to start analysis from
  - `ending_frame`: Frame to end analysis at

- **Member variables**:
  - `params_` (GameParams): Current simulation parameters
  - `state` (GameState): The game state object

- **Key functions**:
  - **Constructor**: Takes two seeds, passes them to GameState constructor
  - **`set_params(params)`**: Sets params_, initializes player position to center, allocates action array
  - **`simulate()`**: Runs the main simulation loop for frame_count iterations, calling `simulate_frame()` each time
  - **`simulate_frame(frame)`**: **Single frame logic**:
    1. Generate player action via `generate_player_action()`
    2. Store the action via `store_action()`
    3. If action is possible (within bounds), move player via `move_player()`
    4. Check and collect coin if player is on it via `collect_coin()`
    5. Spawn new coin if needed via `spawn_coin()`

  - **Helper functions**:
    - `generate_player_action()`: Delegates to player's generate_action()
    - `store_action()`: Records action in both player and game state
    - `is_action_possible()`: Checks if movement would go out of bounds (0 to size-1)
    - `move_player()`: Calls appropriate move function on player
    - `is_player_on_coin()`: Compares player and coin positions
    - `collect_coin()`: Adds coin to player, removes coin from state
    - `spawn_coin()`: Delegates to game state

- **Boundary checking**: Actions are validated against board size. The board is 0-indexed, so valid positions are [0, size-1]. Movement that would go outside is ignored.

---

### Menu Systems

#### `application/main-menu/MainMenu.h` & `application/main-menu/MainMenu.cpp`
- **Purpose**: Displays the main menu and defines menu options

- **`MainMenuOption` enum**:
  - `None = -1`
  - `Exit = 0`
  - `Play = 1`
  - `Save = 2`
  - `Load = 3`
  - `ContinueRewind = 4`
  - `Analyze = 5`

- **`MainMenu::print()`**: Prints a formatted menu with ASCII art border and options 1-5 plus exit (0)

---

#### `application/play-menu/PlayMenu.h` & `application/play-menu/PlayMenu.cpp`
- **Purpose**: Handles game setup - either console input or file input

- **`PlayMenuOption` enum**:
  - `Exit = 0`
  - `ConsoleInput = 1`
  - `FileInput = 2`

- **`PlayMenu::print()`**: Shows play menu options

- **`PlayMenu::get_input()`**: **Gets GameParams from user**:
  1. Gets input method choice (console or file)
  2. If Exit, calls `App::stop()` and returns empty params
  3. If **console mode**: Prompts for each parameter one by one:
     - Map size (2-10)
     - Frame count (1-1000)
     - Game seed (LCG::MIN_SEED to LCG::MAX_SEED)
     - Player seed (LCG::MIN_SEED to LCG::MAX_SEED)
     - Three probabilities (0.0 to 1.0)
     - Starting frame (1 to frame_count)
     - Ending frame (1 to frame_count)
  4. If **file mode**: Opens file via `Util::read_filename_and_open()`, reads all params in order from file

---

### Utilities

#### `util/IVec2.h`
- **Purpose**: Simple 2D integer vector for positions
- **Members**: `uint64_t x`, `uint64_t y`
- **Constructor**: Takes x and y values
- **Used for**: Player position, coin position (via Coin typedef)

---

#### `util/Util.h` & `util/Util.cpp`
- **Purpose**: Console I/O utilities and helper functions

- **Key functions**:
  - **`print_green(text)` / `print_red(text)`**: Colored console output using ANSI escape codes
  - **`clear_console()`**: Clears screen (uses `cls` on Windows, `clear` on other systems)
  - **`pause_console(text)`**: Prints message and waits for keypress (`cin.get()`)
  - **`empty_console()`**: Clears input buffer (ignores remaining characters in cin)
  - **`take_numeric_input<T>(text, bottom, top)`**: **Generic input function**:
    - Displays prompt text
    - Reads input, validates it's within [bottom, top] range
    - Loops until valid input or EOF (throws runtime_error on EOF)
    - Template explicitly instantiated for int, uint64_t, double
  - **`read_filename_and_open()`**: Prompts for filename, opens ifstream, loops on failure

---

### Random Number Generator

#### `lcg/LCG.h` & `lcg/LCG.cpp`
- **Purpose**: Linear Congruential Generator (LCG) - a simple pseudo-random number generator

- **Constants**:
  - `A = 1103515245` (multiplier)
  - `C = 12345` (increment)
  - `M = 2147483648` (2^31, modulus)
  - `MIN_SEED = 0`, `MAX_SEED = M - 1`

- **Formula**: `x_new = (A * x_old + C) % M`

- **Key functions**:
  - **Constructor**: Takes seed, initializes internal state x
  - **`next_int()`**: Generates next integer in [0, M-1] using LCG formula
  - **`next_double()`**: Returns `next_int() / M` as double in [0.0, 1.0)
  - **`next_range(min, max)`**: Returns integer in [min, max] inclusive using `next_double()` scaled to range

- **Deterministic**: Same seed always produces same sequence - crucial for reproducible simulations

---

### Testing Framework

#### `test/ITest.h`
- **Purpose**: Interface for all tests
- **Structure**:
  - `count` (protected int): Number of test cases in this test module
  - Constructor takes count
  - Pure virtual `run() const = 0`: Implement in derived classes
  - `get_count() const`: Returns count

---

#### `test/Tests.h` & `test/Tests.cpp`
- **Purpose**: Test runner - discovers and runs all test modules

- **`Tests::run()`**:
  1. Creates array of test pointers: `LCGTest` and `PlayerTest`
  2. Counts total tests across all modules
  3. Prints "Running X test(s) inside of Y test module(s)..."
  4. Runs each test module, then deletes it
  5. Prints success message if all pass

---

#### `test/tests/LCGTest.h` & `test/tests/LCGTest.cpp`
- **Purpose**: Unit tests for the LCG random number generator (14 tests)

- **Test categories**:
  - **`next_int` tests (5)**: Verify integer generation
    - next_int1: First 3 numbers from seed 1 match expected values
    - next_int2: Seed 0 produces correct sequence
    - next_int3: Max seed (M-1) works correctly
    - next_int4: Two generators with same seed produce identical sequences (100 iterations)
    - next_int5: All values stay in [0, M-1] range (1000 iterations)
  
  - **`next_double` tests (5)**: Verify double normalization
    - next_double1-3: Same as next_int but for doubles, checking exact values
    - next_double4: Two generators produce identical double sequences
    - next_double5: All values are finite and in [0.0, 1.0)
  
  - **`next_range` tests (4)**: Verify range generation
    - next_range1: Two generators produce identical ranged sequences
    - next_range2: Values stay within specified range [1,6]
    - next_range3: Degenerate range (min==max) always returns that value
    - next_range4: Zero seed produces valid 0/1 values

---

#### `test/tests/PlayerTest.h` & `test/tests/PlayerTest.cpp`
- **Purpose**: Unit tests for player behavior (12 tests)

- **Test categories**:
  - **`initial_state`**: Verifies player starts at (0,0), 0 coins, inactive, prev_action=Stay
  - **Activation tests (4)**:
    - activation: With activation_probability=1.0, player becomes active after first generate_action
    - no_activation: With activation_probability=0.0, player stays inactive
    - deactivation: With deactivation_probability=1.0, player activates then immediately deactivates
    - no_deactivation: With deactivation_probability=0.0, player stays active
  - **Action generation tests (5)**: Uses helper `generate_with_seed()` that sets probabilities to defaults (activation=1.0, deactivation=0.0, repeat=0.0) and verifies specific seeds produce specific actions:
    - generate_stay: seed 2 → Stay
    - generate_left: seed 1 → Left
    - generate_right: seed 7 → Right
    - generate_up: seed 6 → Up
    - generate_down: seed 5 → Down
  - **Repeat test**: With repeat_action_probability=1.0, player always repeats previous action
  - **Record test**: Verifies record_action() correctly updates prev_action

---

## Key Implementation Details

### How the Game Simulation Works

1. **Setup**: User provides board size (M), frame count (N), seeds, and probabilities
2. **Initialization**: Player starts at center of M×M board, inactive, with 0 coins
3. **Per frame (N frames total)**:
   - Player generates an action based on probabilities and activation state
   - Action is recorded for history
   - If action is valid (doesn't go off board), player moves
   - If player lands on coin, coin is collected (coin count +1, coin removed)
   - If no coin exists, a new one spawns at random position
4. **Output**: Currently doesn't produce visible output during simulation (just runs and pauses at end)

### Player Behavior Model

The player has two states: **active** and **inactive**.

**When inactive**:
- Always returns Stay action
- Has a chance (activation_probability) to become active each frame

**When active**:
- Has a chance (deactivation_probability) to become inactive (returns Stay)
- Has a chance (repeat_action_probability) to repeat the previous action
- Otherwise, picks a new action based on weighted thresholds:
  - 0.0-0.4: Stay (40%)
  - 0.4-0.55: Left (15%)
  - 0.55-0.7: Right (15%)
  - 0.7-0.85: Up (15%)
  - 0.85-1.0: Down (15%)

This creates a "sticky" player that tends to stay in place, occasionally moves, and has periods of inactivity.

### Memory Management

- `GameState` allocates `actions` array with `new[]` and frees with `delete[]` in destructor
- `Game` creates a `GameState` member (not pointer), so it's automatically cleaned up
- **Potential issue**: In `App::run()`, the `Game*` is created with `new` but never deleted

### Input Validation

All user input goes through `Util::take_numeric_input<T>()` which:
- Loops until valid input within range is provided
- Handles EOF by throwing runtime_error
- Clears error state and buffer on invalid input

---

## Known Issues / Potential Bugs

1. **`GameState::spawn_coin()` logic error**: The function returns early if `!coin_exists`, which means it only runs when a coin DOES exist. This is backwards - it should spawn when there's NO coin.

2. **Memory leak in App::run()**: `Game* game = new Game(...)` is never deleted.

3. **Game object persistence**: The game pointer persists across menu loop iterations. If user plays multiple games, the same Game object is reused (params are updated via set_params). This may be intentional or a bug.

4. **`action_to_char` mapping confusion**: In GameTypes.cpp, Right maps to 'L' and Left maps to 'R', which is counterintuitive (seems like a copy-paste error).

5. **File input parsing**: `PlayMenu::get_input()` reads from file without checking if reads succeed - could silently get garbage values.

---

## Build and Run

**Build** (using CMake):
```bash
cd asp-projekat
mkdir cmake-build-debug
cd cmake-build-debug
cmake ..
make
```

**Run**:
```bash
./asp_projekat
```

Currently runs tests only. To run the actual game, uncomment `App::start()` and `App::run()` in main.cpp.
