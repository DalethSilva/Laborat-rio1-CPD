all: tarefas

tarefas: tarefas.c
	gcc -o tarefas tarefas.c

clean:
	rm -f tarefas

run: tarefas
	./tarefas
