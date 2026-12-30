CC = gcc
CFLAGS = -Wall -Wextra -g
TARGET = main
SRCS = main.c contact.c file.c

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)