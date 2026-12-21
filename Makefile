a.out: obj/main.o obj/grafo.o obj/interprete.o
	g++ obj/main.o obj/grafo.o obj/interprete.o -o a.out

obj/main.o: src/main.cpp src/grafo.h src/interprete.h
	mkdir -p obj
	g++ -c src/main.cpp -o obj/main.o

obj/grafo.o: src/grafo.cpp src/grafo.h
	mkdir -p obj
	g++ -c src/grafo.cpp -o obj/grafo.o

obj/interprete.o: src/interprete.cpp src/interprete.h src/grafo.h
	mkdir -p obj
	g++ -c src/interprete.cpp -o obj/interprete.o

ejecutar: a.out
	python3 src/preparardatos.py
	./a.out

.PHONY: ejecutar