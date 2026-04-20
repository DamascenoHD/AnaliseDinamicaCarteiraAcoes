CXX = g++
CXXFLAGS = -Wall -std=c++11 -Iinclude

OBJ = obj/main.o obj/Acao.o obj/Cliente.o obj/Sistema.o

all: bin/tp1.out

bin/tp1.out: $(OBJ)
	$(CXX) $(CXXFLAGS) -o bin/tp1.out $(OBJ)

obj/main.o: src/main.cpp
	$(CXX) $(CXXFLAGS) -c src/main.cpp -o obj/main.o

obj/Acao.o: src/Acao.cpp
	$(CXX) $(CXXFLAGS) -c src/Acao.cpp -o obj/Acao.o

obj/Cliente.o: src/Cliente.cpp
	$(CXX) $(CXXFLAGS) -c src/Cliente.cpp -o obj/Cliente.o

obj/Sistema.o: src/Sistema.cpp
	$(CXX) $(CXXFLAGS) -c src/Sistema.cpp -o obj/Sistema.o

clean:
	rm -f obj/*.o bin/tp1.out