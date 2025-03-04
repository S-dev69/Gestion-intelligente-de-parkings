all: bin/main

bin/main: obj/main.o obj/Voiture.o obj/Parking.o obj/Route.o obj/Place.o obj/Position.o obj/Date.o obj/Pixel.o obj/Image.o obj/ImageViewer.o
		g++ -g obj/main.o obj/Voiture.o obj/Parking.o obj/Route.o obj/Place.o obj/Position.o obj/Date.o obj/Pixel.o obj/Image.o obj/ImageViewer.o -o bin/main -lSDL2 -lSDL2_image


obj/main.o: src/main.cpp src/Voiture.h src/Parking.h src/Route.h src/Place.h src/Position.h src/Date.h src/Pixel.h src/Image.h src/ImageViewer.h
		g++ -g -Wall -c src/main.cpp -o obj/main.o

obj/Voiture.o: src/Voiture.h src/Voiture.cpp src/Parking.h src/Route.h src/Place.h src/Position.h src/Date.h
		g++ -g -Wall -c src/Voiture.cpp -o obj/Voiture.o

obj/Parking.o: src/Parking.h src/Parking.cpp src/Route.h src/Place.h src/Position.h
		g++ -g -Wall -c src/Parking.cpp -o obj/Parking.o

obj/Route.o: src/Route.h src/Route.cpp src/Position.h
		g++ -g -Wall -c src/Route.cpp -o obj/Route.o

obj/Place.o: src/Place.h src/Place.cpp src/Position.h
		g++ -g -Wall -c src/Place.cpp -o obj/Place.o

obj/Position.o: src/Position.h src/Position.cpp
		g++ -g -Wall -c src/Position.cpp -o obj/Position.o

obj/Date.o: src/Date.h src/Date.cpp
		g++ -g -Wall -c src/Date.cpp -o obj/Date.o

obj/Pixel.o: src/Pixel.h src/Pixel.cpp
		g++ -g -Wall -c src/Pixel.cpp -o obj/Pixel.o

obj/Image.o: src/Image.h src/Image.cpp src/Pixel.h
		g++ -g -Wall -c src/Image.cpp -o obj/Image.o

obj/ImageViewer.o: src/ImageViewer.h src/ImageViewer.cpp src/Pixel.h src/Image.h
		g++ -g -Wall -c src/ImageViewer.cpp -o obj/ImageViewer.o

doc: doc/doxyfile
		cd doc ; doxygen doxyfile

clean:
		rm -f obj/*.o

veryclean: clean
		rm -f bin/main
		rm -rf obj/* doc/html
