
.SUFFIXES:

ifeq ($(strip $(DEVKITARM)),)
$(error DEVKITARM is not configured)
endif

include $(DEVKITARM)/gba_rules

TARGET := roca
BUILD := build
SOURCES := .
INCLUDES := .

ARCH := -mthumb -mthumb-interwork

CFLAGS := -g -Wall -O2 \
-mcpu=arm7tdmi -mtune=arm7tdmi \
$(ARCH)

CFLAGS += $(INCLUDE)

ASFLAGS := -g $(ARCH)

LDFLAGS := -g $(ARCH) -Wl,-Map,$(notdir $@).map

LIBS := -lgba
LIBDIRS := $(LIBGBA)
