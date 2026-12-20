CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Werror

all: magi-progress_bar

magi-progress_bar: main.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

test: magi-progress_bar
	dd if=/dev/urandom of=/tmp/magi_pb_src.bin bs=4096 count=8 status=none
	./magi-progress_bar /tmp/magi_pb_src.bin /tmp/magi_pb_dst.bin
	cmp -s /tmp/magi_pb_src.bin /tmp/magi_pb_dst.bin
	: > /tmp/magi_pb_empty.bin
	./magi-progress_bar /tmp/magi_pb_empty.bin /tmp/magi_pb_empty_dst.bin
	cmp -s /tmp/magi_pb_empty.bin /tmp/magi_pb_empty_dst.bin
	rm -f /tmp/magi_pb_src.bin /tmp/magi_pb_dst.bin /tmp/magi_pb_empty.bin /tmp/magi_pb_empty_dst.bin

clean:
	rm -f magi-progress_bar
