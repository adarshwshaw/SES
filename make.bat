clang -std=c99 -g -c ses.c -o ses.o
llvm-ar rcs ses.lib ses.o
clang -std=c99 -g main.c -o main.exe -lses.lib

