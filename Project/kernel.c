#include <math.h>

void computeC(double* z, double* x1, double* x2, double* y1, double* y2, long long int n) {
	for (long long int i = 0; i < n; i++) {
		double dx = x1[i] - x2[i];
		double dy = y1[i] - y2[i];
		z[i] = sqrt(dx * dx + dy * dy);
	}
}
