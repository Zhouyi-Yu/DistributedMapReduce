# compiler + flags (NO -O!)
CC      := gcc
CFLAGS  := -std=gnu99 -Wall -pthread
LDFLAGS := -pthread

TARGET  := wordcount

# default target (required)
all: $(TARGET)

# final executable
$(TARGET): distwc.o mapreduce.o threadpool.o
	@mkdir -p results
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# distwc uses the mapreduce interface
distwc.o: distwc.c mapreduce.h
	$(CC) $(CFLAGS) -c $<

# mapreduce depends on its own header AND threadpool's header
mapreduce.o: mapreduce.c mapreduce.h threadpool.h
	$(CC) $(CFLAGS) -c $<

# threadpool module
threadpool.o: threadpool.c threadpool.h
	$(CC) $(CFLAGS) -c $<

# run valgrind on the built program (so TA can just `make valgrind`)
.PHONY: valgrind
valgrind: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)

# clean (required)
.PHONY: clean
clean:
	rm -f *.o $(TARGET)
	rm -f results/result-*.txt results/logs.txt results/extended_logs.txt
