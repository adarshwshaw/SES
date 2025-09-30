main: main.c ses.o
	gcc -std=c99 main.c -o main -L. -lses
ses.o: ses.c
	gcc -std=c99 -c ses.c -o ses.o
	ar -rc libses.a ses.o
	ranlib libses.a
