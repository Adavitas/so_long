# 🎮 So Long

### A 2D game built with MiniLibX where the player must collect items and reach the exit while navigating through a maze.

[![42 School](https://img.shields.io/badge/42-School-000000?style=for-the-badge&logo=42&logoColor=white)](https://42.fr/)
[![Language](https://img.shields.io/badge/Language-C-blue?style=for-the-badge&logo=c)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Norminette](https://img.shields.io/badge/Norminette-passing-success?style=for-the-badge)](https://github.com/42School/norminette)
[![Grade](https://img.shields.io/badge/Grade-125%2F100-success?style=for-the-badge)]()

---

## 📋 Table of Contents

- [🎯 About](#-about)
- [✨ Features](#-features)
- [🎮 Game Mechanics](#-game-mechanics)
- [🔧 Installation](#-installation)
- [🚀 Usage](#-usage)
- [🎯 Controls](#-controls)
- [🗺️ Map Format](#️-map-format)
- [📂 Project Structure](#-project-structure)
- [⚠️ Error Handling](#️-error-handling)
- [🛠️ Make Commands](#️-make-commands)
- [🧪 Testing Examples](#-testing-examples)
- [👨‍💻 Author](#-author)
- [📝 License](#-license)

---

## 🎯 About

**So Long** is a 42 School project that creates a simple 2D game using the MiniLibX graphics library. The player must collect all collectibles on the map and reach the exit to win. The game features pathfinding validation, sprite rendering, and event-driven keyboard controls.

### Key Objectives:
- Work with the MiniLibX graphics library
- Handle keyboard events and window management
- Parse and validate map files
- Implement flood-fill algorithm for pathfinding
- Manage memory and prevent leaks

---

## ✨ Features

- ✅ **Custom map parsing** with comprehensive validation
- ✅ **Sprite-based rendering** using XPM images
- ✅ **Pathfinding validation** using flood-fill algorithm
- ✅ **Move counter** displayed in terminal
- ✅ **Multiple keyboard layouts** (WASD, ZQSD, Arrow keys)
- ✅ **Error handling** for 16 different map validation cases
- ✅ **Screen size validation** (prevents maps larger than display)
- ✅ **Memory leak free** - proper cleanup of all resources
- ✅ **Custom libraries** included (libft, ft_printf)

---

## 🎮 Game Mechanics

### Objective
Collect all collectibles (coins) on the map and reach the exit to win the game.

### Rules
1. The player can move in 4 directions (up, down, left, right)
2. The player cannot move through walls
3. All collectibles must be collected before the exit becomes accessible
4. Each move is counted and displayed in the terminal
5. The game ends when the player reaches the exit with all collectibles

### Map Components
- **`1`** - Wall (impassable)
- **`0`** - Empty space (floor)
- **`C`** - Collectible (coin)
- **`E`** - Exit
- **`P`** - Player starting position

---

## 🔧 Installation

```bash
# Clone the repository
git clone https://github.com/Adavitas/so_long.git
cd so_long

# Compile the project
make
```

### Compilation Flags
The project is compiled with: `-Wall -Wextra -Werror`

### Dependencies
- **MiniLibX** (included in `libraries/minilibx-linux/`)
- **X11** and **Xext** libraries
- **libft** (custom C library)
- **ft_printf** (custom printf implementation)

---

## 🚀 Usage

```bash
# Run the game with a map file
./so_long resources/maps/valid/small.ber

# Try different maps
./so_long resources/maps/valid/maze.ber
./so_long resources/maps/valid/large.ber
```

### Example Output
```
Moves: 1
Moves: 2
Moves: 3
...
You won! Total moves: 42
```

---

## 🎯 Controls

| Key | Action |
|-----|--------|
| `W` / `↑` / `Z` | Move Up |
| `S` / `↓` | Move Down |
| `A` / `←` / `Q` | Move Left |
| `D` / `→` | Move Right |
| `ESC` | Exit Game |

*Note: Supports both QWERTY (WASD) and AZERTY (ZQSD) keyboard layouts*

---

## 🗺️ Map Format

### Valid Map Requirements

1. **File Extension**: Must be `.ber`
2. **Rectangular**: All rows must have the same length
3. **Surrounded by Walls**: Map must be enclosed by `1`s
4. **Single Player**: Exactly one `P` (player start)
5. **Single Exit**: Exactly one `E` (exit)
6. **At Least One Collectible**: At least one `C` (coin)
7. **Valid Path**: Player must be able to reach all collectibles and the exit
8. **Valid Tiles**: Only `0`, `1`, `C`, `E`, `P` allowed
9. **Screen Size**: Map dimensions must fit on screen (max 3840x2160)

### Example Valid Map
```
1111111111
1P00C000E1
1111111111
```

### Available Test Maps

#### Valid Maps (8)
- `small.ber` - Simple 3x5 map
- `tiny.ber` - Minimal valid map
- `medium.ber` - Medium complexity
- `large.ber` - Large map
- `maze.ber` - Complex maze
- `complex.ber` - Advanced layout
- `rectangular.ber` - Wide rectangular map
- `challenge.ber` - Challenging map

#### Invalid Maps (16 error cases)
- `error_empty_map.ber` - Empty file
- `error_no_player.ber` - Missing player
- `error_multiple_players.ber` - Multiple players
- `error_no_exit.ber` - Missing exit
- `error_multiple_exits.ber` - Multiple exits
- `error_invalid_tiles.ber` - Invalid characters
- `error_not_rectangular.ber` - Uneven rows
- `error_missing_walls.ber` - Incomplete border
- `error_missing_corner_walls.ber` - Missing corner walls
- `error_no_path_to_exit.ber` - Exit unreachable
- `error_no_path_to_coins.ber` - Coins unreachable
- `error_no_valid_path.ber` - No valid path
- `error_too_small.ber` - Map too small
- `error_too_wide.ber` - Map exceeds screen width
- `error_too_tall.ber` - Map exceeds screen height
- `error_too_large.ber` - Map exceeds both dimensions

---

## 📂 Project Structure

```
so_long/
├── 📄 Makefile                        # Build configuration
├── 📄 test_invalid_maps.sh            # Automated testing script
├── 📂 include/                        # Header files
│   ├── so_long.h                  # Main header
│   ├── libft.h                    # Libft header
│   └── ft_printf.h                # Printf header
├── 📂 src/                            # Source files
│   ├── so_long.c                  # Main entry point
│   ├── map_load.c                 # Map file parsing
│   ├── map_check.c                # Map content validation
│   ├── map_validate.c             # Pathfinding & validation
│   ├── player_moves.c             # Player movement logic
│   ├── render.c                   # Graphics rendering
│   └── cleanup.c                  # Memory cleanup
├── 📂 libraries/                      # External libraries
│   ├── libft/                     # Custom C library
│   ├── ft_printf/                 # Custom printf
│   └── minilibx-linux/            # Graphics library
└── 📂 resources/                      # Game resources
    ├── sprites/                   # XPM sprite images
    │   ├── player.xpm
    │   ├── wall.xpm
    │   ├── floor.xpm
    │   ├── collectible.xpm
    │   └── exit.xpm
    └── maps/                      # Map files
        ├── valid/                 # 8 valid maps
        └── invalid/               # 16 error test maps
```

---

## ⚠️ Error Handling

The program validates maps thoroughly and handles various error cases:

### File Errors
- Invalid file extension (must be `.ber`)
- File not found or cannot be opened
- Empty file

### Map Structure Errors
- Not rectangular (uneven row lengths)
- Map too small (less than 3x3)
- Map exceeds screen dimensions
- Missing surrounding walls
- Missing corner walls

### Map Content Errors
- Missing player start (`P`)
- Multiple player starts
- Missing exit (`E`)
- Multiple exits
- No collectibles (`C`)
- Invalid characters in map

### Pathfinding Errors
- No valid path from player to exit
- Unreachable collectibles
- Unreachable exit

**Error output**: `Error\n[error message]\n` to stderr

---

## 🛠️ Make Commands

```bash
make          # Compile the program
make clean    # Remove object files
make fclean   # Remove object files and executable
make re       # Recompile everything

# Testing commands
make test           # Run with test map
make maps           # List all available maps
make test-invalid   # Test all invalid maps
make test-size      # Test screen size validation
```

---

## 🧪 Testing Examples

```bash
# Test with small map
./so_long resources/maps/valid/small.ber

# Test with complex maze
./so_long resources/maps/valid/maze.ber

# Test all invalid maps (automated)
make test-invalid

# Test individual error cases
./so_long resources/maps/invalid/error_no_player.ber
./so_long resources/maps/invalid/error_no_valid_path.ber

# Test screen size validation
make test-size

# List all available maps
make maps
```

### Automated Testing
The included `test_invalid_maps.sh` script tests all 16 invalid map scenarios:
```bash
bash test_invalid_maps.sh
```

---

## 👨‍💻 Author

**Aleksandre Davitashvili (Adavitas)** - 42 Student

[![GitHub](https://img.shields.io/badge/GitHub-Adavitas-181717?style=for-the-badge&logo=github)](https://github.com/Adavitas)

---

## 📝 License

This project is part of the 42 School curriculum.

This project was created as part of the 42 School common core curriculum.

---

*Made with ❤️ at 42 School*
