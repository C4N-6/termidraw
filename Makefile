
cflags += $(shell pkg-config --cflags ncurses) -DDEBUG -g
libs += $(shell pkg-config --libs ncurses)

out ?= /usr/local

.PHONY: all clean run
all: out/main

run: out/main
	./out/main

out/main: out/obj/main.o out/obj/point.o out/obj/mouse_action.o out/obj/state.o
	mkdir -p out/
	$(CC) $(cflags) $(libs) -o $@ $^

out/obj/main.o: src/main.c src/main.h src/mouse_action.h
	mkdir -p out/obj/
	$(CC) $(cflags) -c -o $@ $<

out/obj/point.o: src/point.c src/point.h src/main.h
	mkdir -p out/obj/
	$(CC) $(cflags) -c -o $@ $<

out/obj/mouse_action.o: src/mouse_action.c src/mouse_action.h src/main.h
	mkdir -p out/obj/
	$(CC) $(cflags) -c -o $@ $<

out/obj/state.o: src/state.c src/state.h
	mkdir -p out/obj/
	$(CC) $(cflags) -c -o $@ $<

out/obj/%.o: src/%.c
	mkdir -p out/obj/
	$(CC) $(cflags) -c -o $@ $<

install: out/main
	mkdir -p $(out)
	cp $< $(out)/draw

clean:
	-rm -rf obj/
