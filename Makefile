ifeq ($(strip $(DEVKITARM)),)
$(error DEVKITARM non impostato)
endif
PREFIX  := $(DEVKITARM)/bin/arm-none-eabi-
CXX     := $(PREFIX)g++
OBJCOPY := $(PREFIX)objcopy
GBAFIX  := $(DEVKITPRO)/tools/bin/gbafix
TARGET  := snake
BUILD   := build
SRCS    := $(shell find source -name '*.cpp')
OBJS    := $(patsubst source/%.cpp,$(BUILD)/%.o,$(SRCS))
DEPS    := $(OBJS:.o=.d)
ARCH     := -mthumb -mthumb-interwork -mcpu=arm7tdmi -mtune=arm7tdmi
CXXFLAGS := $(ARCH) -std=gnu++20 -O2 -g -Wall -Wextra -fno-exceptions -fno-rtti -fno-threadsafe-statics -ffunction-sections -fdata-sections -MMD -MP -Isource
LDFLAGS  := $(ARCH) -specs=gba.specs -Wl,--gc-sections -Wl,-Map,$(BUILD)/$(TARGET).map
.PHONY: all clean run
all: $(TARGET).gba
$(TARGET).gba: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@
	$(GBAFIX) $@ -tSNAKE -cSNKE -m01
$(BUILD)/$(TARGET).elf: $(OBJS)
	$(CXX) $(LDFLAGS) $^ -o $@
$(BUILD)/%.o: source/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@
run: $(TARGET).gba
	open -a mGBA $<
clean:
	rm -rf $(BUILD) $(TARGET).gba
-include $(DEPS)
