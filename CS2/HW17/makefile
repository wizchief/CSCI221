CC = g++
CFLAGS = -Wall -std=c++14

hw17: node.o hw17.o
	$(CC) $(CFLAGS) -o hw17 node.o hw17.o 

hw17.o: hw17.cpp node.hpp
	$(CC) $(CFLAGS) -c hw17.cpp

node.o: node.cpp node.hpp
	$(CC) $(CFLAGS) -c node.cpp

clean:
	rm *.o

submit:
	rm *.o hw17