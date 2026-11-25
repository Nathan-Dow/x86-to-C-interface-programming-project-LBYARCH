#include <stdio.h>
#include <stdlib.h>
#include <time.h>

extern void compute(double* z, double* x1, double* x2, double* y1, double* y2, long long int);

double generate_double(double min, double max) {
	double multiplier = (double)rand() / (double)RAND_MAX;
	return min + multiplier * (max - min);
}

int main() {
	srand((unsigned int)time(NULL));	// make program random
	
	int print_limit = 10;												 // only print 10

	size_t vector_sizes[] = { 1ULL << 20, 1ULL << 24, 1ULL << 28 };		 // length of vectors to test
	size_t size_options = sizeof(vector_sizes) / sizeof(vector_sizes[0]);

	for (int t = 0; t != size_options; t++) {
		
		size_t capacity = vector_sizes[t];
		double* z = malloc(capacity * sizeof(double));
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
			current_limit = capacity;
		}
		else {
			current_limit = print_limit;
		}

		// time the kernel only
		clock_t start_time = clock();
		compute(z, x1, x2, y1, y2, capacity);
		clock_t end_time = clock();

		double processing_time = ((double)end_time - (double)start_time) / CLOCKS_PER_SEC;
		printf("Vector %d took a time of %.5f\n", t, processing_time);

		for (int j = 0; j != current_limit; j++) {
			printf("%.8f", z[j]);

			if (j != current_limit - 1) {
				printf(", ");
			}
			else {
				printf("\n");
			}
		}
		free(z); 
		free(x1); 
		free(x2); 
		free(y1); 
		free(y2);
	}


	return 0;
}