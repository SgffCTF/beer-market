CC ?= gcc
CFLAGS ?= -std=c11 -fno-pie -g -fno-builtin-printf
LDFLAGS ?= -no-pie

TARGET := build/beer_market
SOURCES := app/main.c app/menu.c app/storage/storage.c app/handlers/auth.c app/handlers/beer.c
OBJECTS := $(patsubst app/%.c,build/%.o,$(SOURCES))
DEPFILES := $(OBJECTS:.o=.d)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^

build/%.o: app/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c -o $@ $<

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build

-include $(DEPFILES)
