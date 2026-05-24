CC = g++
CFLAGS = -Wall -std=c++14

hw25: hw25.o gboard.o
	$(CC) $(CFLAGS) -o hw25 hw25.o gboard.o
	
hw25.o: hw25.cpp gboard.hpp
	$(CC) $(CFLAGS) -c hw25.cpp

gboard_test: gboard_tester.o gboard.o
	$(CC) $(CFLAGS) -o gboard_test gboard_tester.o gboard.o
	
gboard_tester.o: gboard_tester.cpp gboard.hpp
	$(CC) $(CFLAGS) -c gboard_tester.cpp
	
gboard.o: gboard.cpp gboard.hpp
	$(CC) $(CFLAGS) -c gboard.cpp
	
clean:
	rm *.o gboard_test
submit:
	rm *.o hw25