# BurgerTime para ZX Spectrum - fase 0

ZCC ?= zcc
TARGET ?= +zx
CFLAGS ?= -vn -O2 -clib=sdcc_iy -startup=31

SOURCES = src/main.c
OUTPUT = build/burgertime

.PHONY: all clean

all: $(OUTPUT).tap

$(OUTPUT).tap: $(SOURCES) | build
	$(ZCC) $(TARGET) $(CFLAGS) -o $(OUTPUT) $(SOURCES) -create-app

build:
	mkdir -p build

clean:
	rm -rf build
