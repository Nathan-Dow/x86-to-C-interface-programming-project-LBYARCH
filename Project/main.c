#include <stdio.h>

extern void compute(double* z, double* x1, double* x2, double* y1, double* y2);

int main() {
	int n = 4;

	double z[1], x1[1], x2[1], y1[1], y2[1];

	z[0] = 0.0;
	x1[0] = 1.5;
	x2[0] = 3.0;
	y1[0] = 4.0;
	y2[0] = 2.0;

	compute(z, x1, x2, y1, y2);

	printf("The sum is: %f", z[0]);


	return 0;
}