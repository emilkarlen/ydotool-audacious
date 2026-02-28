all: out/audydo-type-timestamp out/gen-actii-tbl-entries

out/%.o: src/%.c src/%.h
	gcc -c $< -o $@

out/audydo-type-timestamp: src/type-timestamp.c out/transl-keyboard.o out/audtool.o
	gcc -o $@ src/type-timestamp.c out/transl-keyboard.o out/audtool.o

out/gen-actii-tbl-entries: src/gen-actii-tbl-entries.c
	gcc -o $@ $<

install:
	cp out/audydo-type-timestamp ~/.local/bin
