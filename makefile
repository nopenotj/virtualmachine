clox: src/*.c
	gcc -g -o clox $^

run: clox
	./clox

clean:
	rm -rf clox compile_commands.json

debug: clox
	gdb ./clox

format:
	clang-format -i src/*.c src/*.h



compile_commands.json: makefile
	bear -- make clox

.PHONY: clean run debug
