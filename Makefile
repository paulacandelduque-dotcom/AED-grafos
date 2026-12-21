programa.out: main.o grafo.o interprete.o
	g++ main.o grafo.o interprete.o

main.o: main.cpp grafo.h interprete.h
	g++ -c main.cpp

grafo.o: grafo.cpp grafo.h
	g++ -c grafo.cpp

interprete.o: interprete.cpp interprete.h grafo.h
	g++ -c interprete.cpp

ejecutar:
	python3 preparardatos.py
	./programa.out
