CROSS_COMPILE = aarch64-linux-gnu-
CXX = $(CROSS_COMPILE)g++
AS = $(CROSS_COMPILE)as

CXXFLAGS = -std=c++20 -O3 -march=armv8.5-a+sve2+lse \
           -ffreestanding -nostdlib -fno-exceptions -fno-rtti \
           -I./include

LDFLAGS = -T scripts/linker.ld

SRCS = src/main.cpp
TARGET = bin/aegis_kernel.elf

all: $(TARGET)

$(TARGET): $(SRCS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $(SRCS) $(LDFLAGS) -o $(TARGET)

clean:
	rm -rf bin/
