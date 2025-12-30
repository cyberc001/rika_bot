INCLUDE := -I. `pkg-config --cflags gstreamer-1.0`
FLAGS = -fsanitize=address -Wall -Wextra -g 
LIBS := -ldpp `pkg-config --libs gstreamer-1.0`

CC := g++ $(INCLUDE) $(FLAGS)
CCO := $(CC) -c

all: rika_bot
clean:
	-rm rika_bot
	-rm *.o
	-rm commands/*.o

rika_bot: main.o config.o voice.o command.o commands/radio.o
	$(CC) $^ -o $@ $(LIBS)
main.o: main.cpp
	$(CCO) $< -o $@
config.o: config.cpp config.h
	$(CCO) $< -o $@
voice.o: voice.cpp voice.h
	$(CCO) $< -o $@

command.o: command.cpp command.h
	$(CCO) $< -o $@
commands/radio.o: commands/radio.cpp commands/radio.h command.h voice.h
	$(CCO) $< -o $@
