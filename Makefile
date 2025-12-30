INCLUDE := -I. `pkg-config --cflags gstreamer-1.0`
FLAGS = -Wall -Wextra -g -fsanitize=address
LIBS := -ldpp `pkg-config --libs gstreamer-1.0` -loggz

CC := g++ $(INCLUDE) $(FLAGS)
CCO := $(CC) -c

all: rika_bot
clean:
	-rm rika_bot
	-rm *.o
	-rm commands/*.o

rika_bot: main.o config.o voice.o command.o commands/radio.o commands/yt.o commands/stop.o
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
commands/yt.o: commands/yt.cpp commands/yt.h command.h voice.h
	$(CCO) $< -o $@
commands/stop.o: commands/stop.cpp commands/stop.h command.h voice.h
	$(CCO) $< -o $@
