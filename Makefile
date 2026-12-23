shell: main.cpp tokenise.cpp parse.cpp pipeline.cpp builtin.cpp
	g++ -std=c++17 -o shell main.cpp tokenise.cpp parse.cpp pipeline.cpp builtin.cpp