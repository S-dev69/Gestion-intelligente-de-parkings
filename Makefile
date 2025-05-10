# Cibles par défaut
all: bin/Main bin/MainTest bin/MainResultats  # Ajout de MainResultats comme cible
		cp -r data bin/

# Lien de l'exécutable final avec SFML
bin/Main: obj/Main.o obj/Affichage.o obj/Voiture.o obj/Parking.o obj/Route.o obj/Place.o obj/Position.o obj/Date.o
		g++ -g obj/Main.o obj/Affichage.o obj/Voiture.o obj/Parking.o obj/Route.o obj/Place.o obj/Position.o obj/Date.o -o bin/Main -lsfml-graphics -lsfml-window -lsfml-system

# Lien de l'exécutable des tests régressions
bin/MainTest: obj/MainTest.o obj/Voiture.o obj/Parking.o obj/Route.o obj/Place.o obj/Position.o obj/Date.o
		g++ -g obj/MainTest.o obj/Voiture.o obj/Parking.o obj/Route.o obj/Place.o obj/Position.o obj/Date.o -o bin/MainTest -lsfml-graphics -lsfml-window -lsfml-system

# Nouvelle cible pour MainResultats (Ajout)
bin/MainResultats: obj/MainResultats.o obj/Voiture.o obj/Parking.o obj/Route.o obj/Place.o obj/Position.o obj/Date.o
		g++ -g obj/MainResultats.o obj/Voiture.o obj/Parking.o obj/Route.o obj/Place.o obj/Position.o obj/Date.o -o bin/MainResultats -lsfml-graphics -lsfml-window -lsfml-system

# Compilation de Main.o
obj/Main.o: src/Main.cpp src/Affichage.h
		g++ -g -Wall -c src/Main.cpp -o obj/Main.o

# Compilation de MainTest.o
obj/MainTest.o: src/MainTest.cpp src/Voiture.h src/Parking.h src/Route.h src/Place.h src/Position.h
		g++ -g -Wall -c src/MainTest.cpp -o obj/MainTest.o

# Compilation de MainResultats.o 
obj/MainResultats.o: src/MainResultats.cpp src/Voiture.h src/Parking.h src/Route.h src/Place.h src/Position.h
		g++ -g -Wall -c src/MainResultats.cpp -o obj/MainResultats.o

# Compilation de Affichage.o
obj/Affichage.o: src/Affichage.h src/Affichage.cpp src/Voiture.h src/Parking.h src/Route.h src/Place.h src/Position.h
		g++ -g -Wall -c src/Affichage.cpp -o obj/Affichage.o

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
		rm -f bin/Main bin/MainTest bin/MainResultats  # Ajout de MainResultats dans le nettoyage
		rm -rf obj/* doc/html