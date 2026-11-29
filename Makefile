CC = gcc

CFLAGS = -std=c99 -Wall -Wextra -pedantic
CPPFLAGS = -Iinclude

OBJ = src/main.o src/Dbl.o

ifeq ($(OS), Windows_NT)
    EXE = Dbl.exe
else
    EXE = Dbl
endif

# Pick the delete command based on the shell make is using, not the OS.
# On Windows, make uses sh if it is on PATH (e.g. from Git Bash), else cmd.
# cmd's echo keeps the quotes; sh's strips them.
ifeq ($(shell echo "q"),"q")
    CLEAN_CMD = del /Q *.o src\*.o $(EXE) 2>nul
else
    CLEAN_CMD = rm -f *.o src/*.o $(EXE)
endif

all: $(EXE)

$(EXE): $(OBJ)
	$(CC) $(CFLAGS) $^ -o $(EXE)

src/%.o: src/%.c include/Dbl.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	-$(CLEAN_CMD)

run: $(EXE)
	./$(EXE)

.PHONY: all clean run
