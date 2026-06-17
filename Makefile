CC = gcc

CFLAGS = -Wall -Wextra -Iincludes -Werror

LIB_DIR    = lib
RAYLIB_DIR = raylib_linux
SQLITE_DIR = sqlite3

TARGET = main
SRC    = main.c
SQLITE = $(SQLITE_DIR)/sqlite3.c

LIB3MAN = $(LIB_DIR)/lib3man.a
RAYLIB  = $(RAYLIB_DIR)/libraylib.a

SYS_LIBS = -lGL -lm -lpthread -ldl -lrt -lX11

LIBS = $(LIB3MAN) $(RAYLIB) $(SYS_LIBS)

all: $(TARGET)

$(TARGET): $(SRC) $(SQLITE) $(LIB3MAN)
	$(CC) $(CFLAGS) $(SRC) $(SQLITE) $(LIBS) -o $@

clean:
	rm -f $(TARGET)