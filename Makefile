CC=gcc
OBJS=game.o  main.o utiles.o
EXEC= project_2048
DEBUG = -g
CFLAGS = -std=c99  -Wall -Werror $(DEBUG)

$(EXEC) : $(OBJS)
	$(CC) $(OBJS) -o $@


game.o: game.c utiles.h
main.o: main.c game.h
utiles.o: utiles.c utiles.h


clean: 
	rm -f $(EXEC) $(OBJS)
	
	
	
