# Cibles par défaut
all: bin/main

<<<<<<< HEAD
# Lien de l'exécutable final avec SFML
bin/main: obj/main.o obj/Voiture.o obj/Parking.o obj/Route.o obj/Place.o obj/Position.o obj/Date.o
		g++ -g obj/main.o obj/Voiture.o obj/Parking.o obj/Route.o obj/Place.o obj/Position.o obj/Date.o -o bin/main -lsfml-graphics -lsfml-window -lsfml-system

# Compilation de main.o
=======
bin/main: obj/main.o obj/Voiture.o obj/Parking.o obj/Route.o obj/Place.o obj/Position.o obj/Date.o
		g++ -g obj/main.o obj/Voiture.o obj/Parking.o obj/Route.o obj/Place.o obj/Position.o obj/Date.o -o bin/main -lSDL2 -lSDL2_image

>>>>>>> 9f070b301122d4b88a6147b9d28d015245394b0e
obj/main.o: src/main.cpp src/Voiture.h src/Parking.h src/Route.h src/Place.h src/Position.h src/Date.h
		g++ -g -Wall -c src/main.cpp -o obj/main.o

# Compilation de Voiture.o
obj/Voiture.o: src/Voiture.h src/Voiture.cpp src/Parking.h src/Route.h src/Place.h src/Position.h src/Date.h
		g++ -g -Wall -c src/Voiture.cpp -o obj/Voiture.o

# Compilation de Parking.o
obj/Parking.o: src/Parking.h src/Parking.cpp src/Route.h src/Place.h src/Position.h
		g++ -g -Wall -c src/Parking.cpp -o obj/Parking.o

# Compilation de Route.o
obj/Route.o: src/Route.h src/Route.cpp src/Position.h
		g++ -g -Wall -c src/Route.cpp -o obj/Route.o

# Compilation de Place.o
obj/Place.o: src/Place.h src/Place.cpp src/Position.h
		g++ -g -Wall -c src/Place.cpp -o obj/Place.o

# Compilation de Position.o
obj/Position.o: src/Position.h src/Position.cpp
		g++ -g -Wall -c src/Position.cpp -o obj/Position.o

# Compilation de Date.o
obj/Date.o: src/Date.h src/Date.cpp
		g++ -g -Wall -c src/Date.cpp -o obj/Date.o


doc: doc/doxyfile
		cd doc ; doxygen doxyfile

# Nettoyage des fichiers objets (.o)
clean:
		rm -f obj/*.o

# Nettoyage complet : suppression des fichiers objets et de l'exécutable
veryclean: clean
		rm -f bin/main
		rm -rf obj/* doc/html

