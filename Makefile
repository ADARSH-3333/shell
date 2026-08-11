CC = gcc
CFLAGS = -Wall -Wextra -g
LIBS = -lreadline

TARGET = myshell
SRCS = main.c commands.c utils.c

all: $(TARGET)



$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LIBS)



clean:
	rm -f $(TARGET)
