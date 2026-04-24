# sortview

A terminal-based sorting algorithm visualizer written in C, using ncurses.

![sortview demo](demo.gif)

## Algorithms

| Algorithm      | Best     | Average  | Worst    | Space  |
|----------------|----------|----------|----------|--------|
| Bubble Sort    | O(n)     | O(n²)    | O(n²)    | O(1)   |
| Selection Sort | O(n²)    | O(n²)    | O(n²)    | O(1)   |
| Insertion Sort | O(n)     | O(n²)    | O(n²)    | O(1)   |
| Merge Sort     | O(n log n) | O(n log n) | O(n log n) | O(n) |
| Quick Sort     | O(n log n) | O(n log n) | O(n²)  | O(log n) |

## Requirements

- GCC
- Make
- ncurses library

## Installation

```bash
# Clone the repository
git clone https://github.com/FagnerPL/sortview.git
cd sortview

# Install dependencies (Ubuntu/Debian)
sudo apt install gcc make libncurses5-dev libncursesw5-dev

# Build
make
```

## Usage

```bash
./sortview
```

## Controls

| Key | Action |
|-----|--------|
| `↑` | Navigate up |
| `↓` | Navigate down |
| `A` | Increase array size |
| `Z` | Decrease array size |
| `S` | Increase speed |
| `X` | Decrease speed |
| `ENTER` | Start visualization |
| `Q` | Quit |

## Built With

- **C** — core language
- **ncurses** — terminal rendering
- **Make** — build system

## License

MIT