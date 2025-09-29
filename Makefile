main: main.c ses.o
	gcc -std=c99 main.c ses.o -o main
ses.o: ses.c
	gcc -std=c99 -c ses.c -o ses.o
