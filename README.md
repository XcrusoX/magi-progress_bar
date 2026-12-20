# magi-progress_bar

Binary file copy utility in C++ with a 40-character terminal progress bar.

## Usage

```bash
make
make test
./magi-progress_bar <source> <destination>
```

## Build

```bash
git clone https://github.com/XcrusoX/magi-progress_bar.git
cd magi-progress_bar
make
```

## Behavior

- Reads the source file size, then copies in 8 KiB chunks with `std::ifstream` and `std::ofstream`.
- Handles empty (`0`-byte) files safely and verifies write status.
- Redraws a 40-character ASCII progress bar and completion percentage on `stdout`.
