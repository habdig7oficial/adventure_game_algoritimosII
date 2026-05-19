compile:
	gcc main.c -o game


run: compile
	./game

leaks: compile
	valgrind --leak-check=full --track-origins=yes -- ./game $(ARGS)


