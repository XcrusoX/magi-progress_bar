# magi-progress_bar

File copy utility in C++ with a 40-character terminal progress bar.

## Usage

~~~fish
g++ -O2 -Wall -Wextra src/main.cpp -o magi-progress_bar
./magi-progress_bar <source> <destination>
~~~

## Behavior

- Opens the source file in binary mode at EOF to get total byte size, then seeks back to the start.
- Copies data in 8192-byte chunks using \`ifstream::read\` and \`ofstream::write\`.
- Redraws a 40-char ASCII progress bar and percentage in-place on \`stdout\`.
