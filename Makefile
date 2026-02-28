TYPE_TS_EXE  = out/audydo-type-timestamp
YDT_SE_PC105 = out/ydotool-type-se-pc105

INSTALLS = $(TYPE_TS_EXE) $(YDT_SE_PC105)

all: $(TYPE_TS_EXE) $(YDT_SE_PC105) out/gen-actii-tbl-entries

clean:
	rm -f out/*

out/%.o: src/%.c src/%.h
	gcc -c $< -o $@

$(TYPE_TS_EXE): src/type-timestamp.c out/ydotool-type.o out/transl-keyboard.o out/audtool.o
	gcc -o $@ $< out/ydotool-type.o out/transl-keyboard.o out/audtool.o

$(YDT_SE_PC105): src/ydotool-type-se-pc105.c out/ydotool-type.o out/transl-keyboard.o
	gcc -o $@ $< out/ydotool-type.o out/transl-keyboard.o


out/gen-actii-tbl-entries: src/gen-actii-tbl-entries.c
	gcc -o $@ $<

install:
	cp $(INSTALLS) /usr/local/bin
