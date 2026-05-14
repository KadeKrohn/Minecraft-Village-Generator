.default: all

all: gen-village

clean:
	rm -f gen-village *.o

gen-village: main.o task_a.o task_b.o task_c.o plots.o connected_nodes.o house.o room.o linked_list.o global_functions.o queue.o create_connections.o create_path.o furniture.o
	g++ -Wall -Werror -std=c++17 -g -O -o $@ $^ -lmcpp

%.o: %.cpp
	g++ -Wall -Werror -std=c++17 -g -O -c $^
