all: build

build:
	cd src && make

pack:
	cd src && zip ../Tema_1_Iulian_Gavrilita_313CD.zip *.c *.h Makefile

clean:
	cd src && make clean
	rm -rf transpiler
