SIM ?= Vtb_gates
all: build run
build:
	verilator --binary --timing -j 0 -Wall -Wno-fatal --top-module tb_gates \
	  gates.v tb_gates.v --Mdir obj_dir -o $(SIM)
run:
	./obj_dir/$(SIM)
clean:
	rm -rf obj_dir
.PHONY: all build run clean
