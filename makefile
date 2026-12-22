CC = gcc
CFLAGS = -Wextra -Werror -O2

all: build/libhomeaccounting_storage_engine.a clean

src/buffer_pool_manager.o: src/buffer_pool_manager.c src/buffer_pool_manager.h
	gcc -c $(CFLAGS) src/buffer_pool_manager.c -o src/buffer_pool_manager.o

src/io.o: src/io.c src/io.h
	gcc -c $(CFLAGS) src/io.c -o src/io.o

src/query_execution.o: src/query_execution.c src/query_execution.h
	gcc -c $(CFLAGS) src/query_execution.c -o src/query_execution.o

src/homeaccounting_storage_engine.o: src/homeaccounting_storage_engine.c include/homeaccounting_storage_engine.h src/query_execution.c src/query_execution.h src/io.c src/io.h src/buffer_pool_manager.c src/buffer_pool_manager.h
	gcc -c $(CFLAGS) src/homeaccounting_storage_engine.c -o src/homeaccounting_storage_engine.o

build/libhomeaccounting_storage_engine.a: src/homeaccounting_storage_engine.o src/io.o src/buffer_pool_manager.o src/query_execution.o
	mkdir -p build
	ar rcs build/libhomeaccounting_storage_engine.a src/homeaccounting_storage_engine.o src/io.o src/buffer_pool_manager.o src/query_execution.o

clean:
	rm -f src/io.o src/query_execution.o src/buffer_pool_manager.o src/homeaccounting_storage_engine.o

.PHONY: all clean