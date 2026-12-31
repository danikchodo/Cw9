all:
	gcc -Wall --pedantic src/*.c -o bin/gauss

test: all
	bin/gauss dane/A dane/b
	bin/gauss dane/A_3x3 dane/b_3x3
	bin/gauss dane/A_pivot dane/b_pivot
