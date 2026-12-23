CC = arm-none-eabi-g++
MACH = cortex-m4

SRCDIR = src
INCDIR = include
BUILDDIR = build

TARGET = $(BUILDDIR)/final.elf

# Find all .cpp files recursively
CPP_SOURCES := $(shell find $(SRCDIR) -name '*.cpp')


OBJECTS := $(CPP_SOURCES:$(SRCDIR)/%.cpp=$(BUILDDIR)/%.o)

CFLAGS = -c -mcpu=$(MACH) -mthumb -std=gnu++20 -Wall \
         -ffreestanding -fno-exceptions -fno-rtti \
         -g -O0 \
         -I$(INCDIR)

LDFLAGS = -mcpu=$(MACH) -mthumb \
          -T ls.ld \
          -Wl,-Map=$(BUILDDIR)/final.map \
          -Wl,--gc-sections \
          -Wl,-z,max-page-size=0x1000 \
          -nostartfiles \
          -g

all: $(BUILDDIR) $(TARGET)

# Ensure build directory exists
$(BUILDDIR):
	mkdir -p $(BUILDDIR)

# Compile any src/**/file.cpp -> build/**/file.o
$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Link everything
$(TARGET): $(OBJECTS) ls.ld
	$(CC) $(LDFLAGS) -o $@ $(OBJECTS)

# ---- Flashing over USB-C (run on the host, not in docker) ----
OBJCOPY = arm-none-eabi-objcopy
NRFUTIL = .venv/bin/adafruit-nrfutil
PORT ?= /dev/ttyACM0
# Separate from build/, which docker creates as root
DFUDIR = dfu

# Install the flashing tool into a local virtual environment
tools: $(NRFUTIL)

$(NRFUTIL):
	python3 -m venv .venv
	echo '*' > .venv/.gitignore
	.venv/bin/pip install adafruit-nrfutil

$(DFUDIR)/final.hex: $(TARGET)
	mkdir -p $(DFUDIR)
	$(OBJCOPY) -O ihex $< $@

# 0x0123 = SoftDevice S140 7.3.0, which is what the 0x27000 in ls.ld assumes
$(DFUDIR)/final.zip: $(DFUDIR)/final.hex | $(NRFUTIL)
	$(NRFUTIL) dfu genpkg --dev-type 0x0052 --sd-req 0x0123 --application $< $@

package: $(DFUDIR)/final.zip

# If the board is not in its bootloader yet (2886:0045), start it with a 1200 baud touch
flash: package
	@test -e $(PORT) || { echo "$(PORT) not found: double-tap RST, then retry"; exit 1; }
	@if lsusb -d 2886:0045 >/dev/null; then T=; else T="--touch 1200"; fi; \
	$(NRFUTIL) --verbose dfu serial --package $(DFUDIR)/final.zip -p $(PORT) -b 115200 --singlebank $$T

.PHONY: all tools package flash clean clean_all

clean:
	rm -rf $(BUILDDIR) $(TARGET)

clean_all:
	rm -rf $(BUILDDIR) $(TARGET) *.map