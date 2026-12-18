EXECUTABLE = generator
COMPILATEUR = g++
COMPILE = $(COMPILATEUR) -c
OPTIONS = -m64 -O4 -fPIC -DNDEBUG -DIL_STD -std=c++0x -Wall -Wextra
LIBS    = -m64 -lm -pthread

OBJS    = generator.o bibrand2.o

$(EXECUTABLE): $(OBJS)
	$(COMPILATEUR) -o $(EXECUTABLE) $(OBJS) $(LIBS) $(OPTIONS)

generator.o: generator.cpp
	$(COMPILE) $(OPTIONS) generator.cpp

bibrand2.o: bibrand2.cpp
	$(COMPILE) $(OPTIONS) bibrand2.cpp

all: main

clean:
	rm -fr generator *.o
