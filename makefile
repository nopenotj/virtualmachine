TEST_TARGETS := $(patsubst test/%.c,out/%,$(wildcard test/*))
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

test: $(TEST_TARGETS)
	echo "Running all tests.."
	@for t in $^; do ./$$t; done

out:
	mkdir out

out/test_%: test/test_%.c | out
	gcc -g -o $@ $< $(filter-out src/main.c,$(wildcard src/*.c))


compile_commands.json: makefile
	bear -- make clox $(TEST_TARGETS)

.PHONY: clean run debug test
