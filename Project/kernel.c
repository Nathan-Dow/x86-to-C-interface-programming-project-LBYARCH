#include <stdio.h>
#include <math.h>

void computeC(double* z, double* x1, double* x2, double* y1, double* y2, long long int n) {
	for (int i = 0; i < n; i++) {
		double x = pow(x1[i] - x2[i], 2);
		double y = pow(y1[i] - y2[i], 2);
		double ans = sqrt(x + y);
		z[i] = ans;
	}
}