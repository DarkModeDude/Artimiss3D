target: main.cpp pickcells/pickcells.cpp pickcells/pickcells.hpp
	g++ -std=c++17 main.cpp pickcells/pickcells.cpp -I/opt/homebrew/opt/sfml/include -L/opt/homebrew/opt/sfml/lib -lsfml-graphics -lsfml-system -lsfml-window -o runnable
	./runnable