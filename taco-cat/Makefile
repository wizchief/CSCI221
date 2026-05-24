#Oche Tony Ali's work renamed and resubmitted to follow style guidelines.

CC = g++
CFLAGS = -Wall -std=c++14

lab07: stack.o queue.o lab07.o
	$(CC) $(CFLAGS) stack.o queue.o lab07.o -o lab07

lab07.o: lab07.cpp stack.hpp queue.hpp
	$(CC) $(CFLAGS) -c lab07.cpp

queue_driver: queue.o queue_driver.o
	$(CC) $(CFLAGS) -o queue_driver queue.o queue_driver.o

queue_driver.o: queue_driver.cpp queue.hpp
	$(CC) $(CFLAGS) -c queue_driver.cpp

queue.o: queue.cpp queue.hpp
	$(CC) $(CFLAGS) -c queue.cpp

stack_driver: stack.o stack_driver.o
	$(CC) $(CFLAGS) -o stack_driver stack.o stack_driver.o 

stack_driver.o: stack_driver.cpp stack.hpp
	$(CC) $(CFLAGS) -c stack_driver.cpp

stack.o: stack.cpp stack.hpp
	$(CC) $(CFLAGS) -c stack.cpp

clean:
	rm *.o

submit:
	rm *.o lab07
