#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

extern void computeAsm(double* z, double* x1, double* x2, double* y1, double* y2, long long int);

double generate_double(double min, double max) {
	double multiplier = (double)rand() / (double)RAND_MAX;
	return min + multiplier * (max - min);
}

int main() {
	srand((unsigned int)time(NULL));	// make program random
	
	int print_limit = 10;												 // only print 10

	size_t vector_sizes[] = { 1ULL << 20, 1ULL << 24, 1ULL << 28 };		 // length of vectors to test
	size_t size_options = sizeof(vector_sizes) / sizeof(vector_sizes[0]);

	int total_runs = 0;
	double total_run_time = 0;
	double total_run_time_asm = 0;
	double total_run_time_c = 0;

	for (int t = 0; t != size_options; t++) {
		
		size_t capacity = vector_sizes[t];
		double* zAsm = malloc(capacity * sizeof(double));
		double* zC = malloc(capacity * sizeof(double));
		double* x1 = malloc(capacity * sizeof(double));
		double* x2 = malloc(capacity * sizeof(double));
		double* y1 = malloc(capacity * sizeof(double));
		double* y2 = malloc(capacity * sizeof(double));

		for (size_t i = 0; i != capacity; i++) {
			x1[i] = generate_double(-100.0, 100.0);
			x2[i] = generate_double(-100.0, 100.0);
			y1[i] = generate_double(-100.0, 100.0);
			y2[i] = generate_double(-100.0, 100.0);
		}

		// only print up to minimum of capacity and limit
		int current_limit;
		if (capacity < print_limit) {
			current_limit = (int)capacity;
		}
		else {
			current_limit = print_limit;
		}

		// time the kernel only
		clock_t start_time = clock();
		computeAsm(zAsm, x1, x2, y1, y2, capacity);
		clock_t end_time_asm = clock();
		computeC(zC, x1, x2, y1, y2, capacity);
		clock_t end_time_c = clock();

		int capacity_size = (int)log2((double)capacity);
		double processing_time_asm = ((double)end_time_asm - (double)start_time) / CLOCKS_PER_SEC;
		double processing_time_c = ((double)end_time_c - (double)end_time_asm) / CLOCKS_PER_SEC;
		double processing_time_total = processing_time_asm + processing_time_c;

		printf("Vector %d: 2^%d (%d calculations)\n", t, capacity_size, capacity_size);
		printf("ASM run time: %.5f (Average: %.5f)\n", processing_time_asm, processing_time_asm / capacity_size);
		printf("C run time: %.5f (Average: %.5f)\n", processing_time_c, processing_time_c / capacity_size);
		printf("Total run time: %.5f (Average: %.5f)\n", processing_time_total, processing_time_total / capacity_size);

		for (int j = 0; j != current_limit; j++) {
			int is_matching = zAsm[j] == zC[j];
			char match_symbol = is_matching ? 'Y' : 'N';
			printf("%d. ASM: %.8f / C: %.8f [MATCH: %c]\n", j + 1, zAsm[j], zC[j], match_symbol);
		}

		printf("\n");

		free(zAsm);
		free(zC);
		free(x1); 
		free(x2); 
		free(y1); 
		free(y2);

		total_runs += capacity_size;
		total_run_time_asm += processing_time_asm;
		total_run_time_c += processing_time_c;
		total_run_time += processing_time_total;
	}

	printf("OVERALL STATS (%d calculations)\n", total_runs);
	printf("ASM run time: %.5f (Average: %.5f)\n", total_run_time_asm, total_run_time_asm / total_runs);
	printf("C run time: %.5f (Average: %.5f)\n", total_run_time_c, total_run_time_c / total_runs);
	printf("Total run time: %.5f (Average: %.5f)\n", total_run_time, total_run_time / total_runs);

	return 0;
}