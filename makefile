all: bin/Mafia.exe

Mafia: src/main.cpp src/arbol.cpp src/sucesion_jefe.cpp
	g++ src/main.cpp src/arbol.cpp src/sucesion_jefe.cpp -o bin/Mafia

clean:
	rm -f bin/Mafia
	
run: bin/Mafia.exe
	./bin/Mafia.exe