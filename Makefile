TARGET := boot
BUILD := build
SOURCES := source
DATA := data assets
INCLUDES :=

CFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
OFILES := $(CFILES:.c=.o)

CFLAGS := -O2 -Wall $(MACHDEP) $(INCLUDE)
CXXFLAGS := $(CFLAGS)
LDFLAGS := $(MACHDEP) -Wl,-Map,$(notdir $@).map

LIBS := -lwiiuse -lbte -logc

.PHONY: all clean
all: $(TARGET).dol

%.o: source/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).dol: $(OFILES)
	$(CC) $(LDFLAGS) -o $(TARGET).elf $(OFILES) $(LIBS)
	$(ELF2DOL) $(TARGET).elf $(TARGET).dol

clean:
	rm -f $(OFILES) $(TARGET).elf $(TARGET).dol $(TARGET).elf.map

-include $(DEVKITPPC)/wii_rules
