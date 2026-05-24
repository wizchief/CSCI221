CC = g++
CFLAGS = -Wall -std=c++14

main_alt: main_alt.o rounds.o comparison.o winchance.o player.o river.o deck.o card.o
	$(CC) $(CFLAGS) -o main_alt main_alt.o rounds.o comparison.o winchance.o player.o river.o deck.o card.o

main_alt.o: main_alt.cpp player.hpp rounds.hpp comparison.hpp
	$(CC) $(CFLAGS) -c main_alt.cpp

main: main.o rounds.o comparison.o winchance.o player.o river.o deck.o card.o
	$(CC) $(CFLAGS) -o main main.o rounds.o comparison.o winchance.o player.o river.o deck.o card.o

main.o: main.cpp player.hpp rounds.hpp comparison.hpp
	$(CC) $(CFLAGS) -c main.cpp

rounds.o: rounds.hpp rounds.cpp player.hpp
	$(CC) $(CFLAGS) -c rounds.cpp

comparison_driver: comparison_driver.o player.o comparison.o winchance.o river.o deck.o card.o 
	$(CC) $(CFLAGS) -o comparison_driver comparison_driver.o comparison.o winchance.o player.o river.o deck.o card.o

comparison_driver.o: comparison_driver.cpp player.hpp comparison.hpp
	$(CC) $(CFLAGS) -c comparison_driver.cpp

comparison.o: player.hpp comparison.cpp comparison.hpp
	$(CC) $(CFLAGS) -c comparison.cpp

winchance_driver: winchance_driver.o winchance.o player.o river.o deck.o card.o comparison.o
	$(CC) $(CFLAGS) -o winchance_driver winchance_driver.o winchance.o player.o river.o deck.o card.o comparison.o

winchance_driver.o: winchance.hpp player.hpp winchance_driver.cpp
	$(CC) $(CFLAGS) -c winchance_driver.cpp

winchance.o: player.hpp winchance.hpp winchance.cpp  
	$(CC) $(CFLAGS) -c winchance.cpp

player.o: player.hpp player.cpp
	$(CC) $(CFLAGS) -c player.cpp

river.o: river.hpp river.cpp card.hpp 
	$(CC) $(CFLAGS) -c river.cpp

deck.o: card.hpp deck.hpp deck.cpp 
	$(CC) $(CFLAGS) -c deck.cpp

card.o: card.cpp card.hpp #presumably this works if everything above it does
	$(CC) $(CFLAGS) -c card.cpp

clean:
	rm -f *.o comparison_driver winchance_driver main_alt main
