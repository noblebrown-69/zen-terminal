CC = g++
CFLAGS = -std=c++17 -Wall -Wextra -I.
LDFLAGS = -lncursesw
TARGET = zenterminal

all: $(TARGET)

$(TARGET): main.o
	$(CC) $(CFLAGS) main.o $(LDFLAGS) -o $@

main.o: main.cpp
	$(CC) $(CFLAGS) -c main.cpp

clean:
	rm -f *.o $(TARGET)
