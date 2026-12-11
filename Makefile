win:
	cl /W4 main.c /O2 /link /out:human.exe

gnu:
	cc main.c -o human -O3
