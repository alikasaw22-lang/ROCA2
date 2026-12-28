
# Build for Game Boy Advance with devkitARM/devkitPro
TARGET      := roca
BUILD       := build
SOURCES     := .
INCLUDES    := .

CFLAGS      := -g -Wall -Wextra -O2 -mthumb -mthumb-interwork
CXXFLAGS    := $(CFLAGS)
LDFLAGS     := -g -mthumb -mthumb-interwork -specs=gba.specs -Wl,-Map,$(notdir $@).map
LIBS        := -lgba

include $(DEVKITARM)/gba_rules
