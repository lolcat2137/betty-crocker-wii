
include $(DEVKITPPC)/wii_rules

TARGET := boot
BUILD := build
SOURCES := source
CFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
OFILES := $(CFILES:.c=.o)

CFLAGS := -O2 -Wall $(MACHDEP) -I$(LIBOGC_INC)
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
