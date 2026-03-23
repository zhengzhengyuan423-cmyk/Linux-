all: server client

server: Server.cpp
	g++ -o $@ $^

client: Client.cpp
	g++ -o $@ $^

.PHONY: clean
clean:
	rm -f server client log_fifo