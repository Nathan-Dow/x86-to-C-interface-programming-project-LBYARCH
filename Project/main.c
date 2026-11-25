#include <stdio.h>

extern void compute(double* z, double* x1, double* x2, double* y1, double* y2, long long int);

int main() {
	long long int n = 4;

	double z[4], x1[4], x2[4], y1[4], y2[4];

	z[0] = 0.0;
	x1[0] = 1.5; x1[1] = 4.0; x1[2] = 3.5; x1[3] = 2.0;
	x2[0] = 3.0; x2[1] = 2.5; x2[2] = 2.5; x2[3] = 1.0;
	y1[0] = 4.0; y1[1] = 3.0; y1[2] = 3.5; y1[3] = 3.0;
	y2[0] = 2.0; y2[1] = 2.5; y2[2] = 1.0; y2[3] = 1.5;

	compute(z, x1, x2, y1, y2, n);

	for (int i = 0; i != n; i++) {
		printf("%.8f", z[i]);

		if (i != n - 1) {
			printf(", ");
		}
	}


	return 0;
}