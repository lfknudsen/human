win:
	cl /W4 main.c getopt.c /O2 /link /out:human.exe

gnu:
	cc main.c -o human -O3
