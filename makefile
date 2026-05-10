all: compile run

compile:
	g++ -g -I ./include/ -o ./lib/Agac.o -c ./src/Agac.cpp
	g++ -g -I ./include/ -o ./lib/Kuyruk.o -c ./src/Kuyruk.cpp
	g++ -g -I ./include/ -o ./lib/List.o -c ./src/List.cpp
	g++ -g -I ./include/ -o ./lib/Dosya.o -c ./src/Dosya.cpp
	g++ -g -I ./include/ -o ./bin/Main ./lib/Agac.o ./lib/Kuyruk.o ./lib/List.o ./lib/Dosya.o ./src/Main.cpp

run: compile
	./bin/Main