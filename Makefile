build:
	mpicxx -fopenmp -c main.c -o main.o
	mpicxx -fopenmp -c cFunctions.c -o cFunctions.o
	mpicxx -fopenmp -o exec main.o cFunctions.o 

clean:
	rm -f *.o ./exec

run1:
	rm -f *.o ./exec
	mpicxx -fopenmp -c main.c -o main.o
	mpicxx -fopenmp -c cFunctions.c -o cFunctions.o
	mpicxx -fopenmp -o exec main.o cFunctions.o 
	mpiexec -np 8 ./exec table1.txt

run2:
	rm -f *.o ./exec
	mpicxx -fopenmp -c main.c -o main.o
	mpicxx -fopenmp -c cFunctions.c -o cFunctions.o
	mpicxx -fopenmp -o exec main.o cFunctions.o 
	mpiexec -np 4 ./exec table2.txt

run3:
	rm -f *.o ./exec
	mpicxx -fopenmp -c main.c -o main.o
	mpicxx -fopenmp -c cFunctions.c -o cFunctions.o
	mpicxx -fopenmp -o exec main.o cFunctions.o 
	mpiexec -np 4 ./exec table3.txt

rund:
	rm -f *.o ./exec
	mpicxx -fopenmp -c main.c -o main.o
	mpicxx -fopenmp -c cFunctions.c -o cFunctions.o
	mpicxx -fopenmp -o exec main.o cFunctions.o 
	mpiexec -np 3 ./exec tableDef.txt input.txt

runs:
	rm -f *.o ./exec
	gcc -c mainS.c -o mainS.o
	gcc -c cFunctions.c -o cFunctions.o
	gcc -o exec mainS.o cFunctions.o 
	./exec tableDef.txt





