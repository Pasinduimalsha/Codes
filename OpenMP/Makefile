# OpenMP compilation on macOS (requires: brew install libomp)
# Apple clang needs libomp - use these flags instead of plain -fopenmp

CC = clang
OMP_FLAGS = -Xclang -fopenmp -L$(shell brew --prefix libomp)/lib -I$(shell brew --prefix libomp)/include -lomp

hello_world: hello_world.c
	$(CC) $(OMP_FLAGS) hello_world.c -o hello_world

loop-omp_workshare1: loop-omp_workshare1.c
	$(CC) $(OMP_FLAGS) loop-omp_workshare1.c -o loop-omp_workshare1

section-omp-workshare1: section-omp-workshare1.c
	$(CC) $(OMP_FLAGS) section-omp-workshare1.c -o section-omp-workshare1

reduction-omp: reduction-omp.c
	$(CC) $(OMP_FLAGS) reduction-omp.c -o reduction-omp

omp_orphan: omp_orphan.c
	$(CC) $(OMP_FLAGS) omp_orphan.c -o omp_orphan

omp_mm: omp_mm.c
	$(CC) $(OMP_FLAGS) omp_mm.c -o omp_mm

omp_env: omp_env.c
	$(CC) $(OMP_FLAGS) omp_env.c -o omp_env

ser_pi_calc: ser_pi_calc.c
	$(CC) ser_pi_calc.c -o ser_pi_calc

run: hello_world
	./hello_world

run-workshare: loop-omp_workshare1
	./loop-omp_workshare1

run-sections: section-omp-workshare1
	./section-omp-workshare1

run-reduction: reduction-omp
	./reduction-omp

run-orphan: omp_orphan
	./omp_orphan

run-mm: omp_mm
	./omp_mm

run-env: omp_env
	./omp_env

run-pi: ser_pi_calc
	./ser_pi_calc

clean:
	rm -f hello_world loop-omp_workshare1 section-omp-workshare1 reduction-omp omp_orphan omp_mm omp_env ser_pi_calc

.PHONY: run run-workshare run-sections run-reduction run-orphan run-mm run-env run-pi clean
