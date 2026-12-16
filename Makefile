CC = gcc
RAYLIB_PATH ?= C:/raylib

ifeq ($(OS),Windows_NT)
	CFLAGS = -Wall -Iraylib/include -I$(RAYLIB_PATH)/include -I$(RAYLIB_PATH)/raylib/src
	LDFLAGS = -Lraylib/lib -L$(RAYLIB_PATH)/lib -L$(RAYLIB_PATH)/raylib/src
	LDLIBS = -lraylib -lopengl32 -lgdi32 -lwinmm
else ifeq ($(shell uname -s),Darwin)
	CFLAGS = -Wall -Iraylib/include -I/opt/homebrew/include -I/usr/local/include
	LDFLAGS = -Lraylib/lib -L/opt/homebrew/lib -L/usr/local/lib
	LDLIBS = -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreAudio -framework CoreVideo
else
	CFLAGS = -Wall -Iraylib/include -I/usr/local/include
	LDFLAGS = -Lraylib/lib -L/usr/local/lib -Wl,-rpath,/usr/local/lib
	LDLIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif

ifeq ($(shell echo "sh"),sh)
	MKDIR_BUILD = mkdir -p build
	RM_CLEAN = rm -rf build jogo.exe test_batalha.exe test_baralho.exe test_personagem.exe test_turno.exe
	RUN_JOGO = ./jogo.exe
	RUN_TESTS = ./test_personagem.exe && ./test_turno.exe && ./test_batalha.exe && ./test_baralho.exe
else
	MKDIR_BUILD = if not exist build mkdir build
	RM_CLEAN = if exist build rmdir /s /q build & if exist jogo.exe del /q jogo.exe & if exist test_batalha.exe del /q test_batalha.exe & if exist test_baralho.exe del /q test_baralho.exe & if exist test_personagem.exe del /q test_personagem.exe & if exist test_turno.exe del /q test_turno.exe
	RUN_JOGO = .\jogo.exe
	RUN_TESTS = .\test_personagem.exe && .\test_turno.exe && .\test_batalha.exe && .\test_baralho.exe
endif

OBJS = build/personagem.o build/turno.o build/main.o build/carta.o build/batalha.o build/baralho.o build/jogo.o build/interface.o

.PHONY: all run test clean

all: jogo.exe

jogo.exe: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o jogo.exe $(LDFLAGS) $(LDLIBS)

build/personagem.o: src/personagem.c src/personagem.h | build
	$(CC) $(CFLAGS) -c src/personagem.c -o build/personagem.o

build/turno.o: src/turno.c src/turno.h src/personagem.h | build
	$(CC) $(CFLAGS) -c src/turno.c -o build/turno.o

build/carta.o: src/carta.c src/carta.h | build
	$(CC) $(CFLAGS) -c src/carta.c -o build/carta.o

build/batalha.o: src/batalha.c src/batalha.h src/personagem.h src/turno.h | build
	$(CC) $(CFLAGS) -c src/batalha.c -o build/batalha.o

build/jogo.o: src/jogo.c src/jogo.h src/batalha.h src/baralho.h src/carta.h src/personagem.h src/turno.h | build
	$(CC) $(CFLAGS) -c src/jogo.c -o build/jogo.o

build/interface.o: src/interface.c src/interface.h src/jogo.h src/batalha.h src/baralho.h src/carta.h src/personagem.h src/turno.h | build
	$(CC) $(CFLAGS) -c src/interface.c -o build/interface.o

build/main.o: src/main.c src/jogo.h src/interface.h src/personagem.h src/turno.h src/carta.h src/batalha.h src/baralho.h | build
	$(CC) $(CFLAGS) -c src/main.c -o build/main.o

test_personagem.exe: tests/test_personagem.c build/personagem.o
	$(CC) $(CFLAGS) tests/test_personagem.c build/personagem.o -o test_personagem.exe

test_turno.exe: tests/test_turno.c build/turno.o build/personagem.o
	$(CC) $(CFLAGS) tests/test_turno.c build/turno.o build/personagem.o -o test_turno.exe

test_batalha.exe: tests/test_batalha.c build/batalha.o build/personagem.o build/turno.o
	$(CC) $(CFLAGS) tests/test_batalha.c build/batalha.o build/personagem.o build/turno.o -o test_batalha.exe

test_baralho.exe: tests/test_baralho.c build/baralho.o
	$(CC) $(CFLAGS) tests/test_baralho.c build/baralho.o -o test_baralho.exe

test: test_personagem.exe test_turno.exe test_batalha.exe test_baralho.exe
	$(RUN_TESTS)

build/baralho.o: src/baralho.c src/baralho.h | build
	$(CC) $(CFLAGS) -c src/baralho.c -o build/baralho.o

build:
	$(MKDIR_BUILD)

run: jogo.exe
	$(RUN_JOGO)

clean:
	$(RM_CLEAN)
