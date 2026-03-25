#include "predictsvm.hpp"

int predictsvm(int a,int b,int c,int d,int e,int f){

#pragma HLS INTERFACE s_axilite port=return bundle=CRTL_BUS
#pragma HLS INTERFACE s_axilite port=a bundle=CRTL_BUS
#pragma HLS INTERFACE s_axilite port=b bundle=CRTL_BUS
#pragma HLS INTERFACE s_axilite port=c bundle=CRTL_BUS
#pragma HLS INTERFACE s_axilite port=d bundle=CRTL_BUS
#pragma HLS INTERFACE s_axilite port=e bundle=CRTL_BUS
#pragma HLS INTERFACE s_axilite port=f bundle=CRTL_BUS

	int i=0,j=0,k=0,l=0,r=0;

	float features[6] = {0.0};
	features[0] = *(float*)&a;
	features[1] = *(float*)&b;
	features[2] = *(float*)&c;
	features[3] = *(float*)&d;
	features[4] = *(float*)&e;
	features[5] = *(float*)&f;

	float kernels[N_VECTORS];
	float kernel;

	int starts[N_ROWS];
	int start;

	int ends[N_ROWS];

	float decisions[N_INTERCEPTS];
	float tmp;

	for(i = 0; i < N_VECTORS; i++){
		kernel = 0.;
		for (j = 0; j < N_FEATURES; j++) {
			kernel += vectors[i][j] * features[j];
		}
		kernels[i] = kernel;
	}

	for (i = 0; i < N_ROWS; i++) {
		if (i != 0) {
			start = 0;
			for (j = 0; j < i; j++) {
				start += weights[j];
			}
			starts[i] = start;
		}
		else {
			starts[0] = 0;
		}
	}

	for (i = 0; i < N_ROWS; i++) {
		ends[i] = weights[i] + starts[i];
	}

	for (i = 0, r = 0, l = N_ROWS; i < l; i++) {
		for (j = i + 1; j < l; j++) {
			tmp = 0.;
			for (k = starts[j]; k < ends[j]; k++) {
				tmp += kernels[k] * coefficients[i][k];
			}
			for (k = starts[i]; k < ends[i]; k++) {
				tmp += kernels[k] * coefficients[j - 1][k];
			}
			decisions[r] = tmp + intercepts[r];
			r = r + 1;
		}
	}

	int votes[N_INTERCEPTS];
	for (i = 0, r = 0, l = N_ROWS; i < l; i++) {
		for (j = i + 1; j < l; j++) {
			votes[r] = decisions[r] > 0 ? i : j;
			r = r + 1;
		}
	}

	int amounts[N_CLASSES];
	for (i = 0, l = N_CLASSES; i < l; i++) {
		amounts[i] = 0;
	}
	for (i = 0; i < N_INTERCEPTS; i++) {
		amounts[votes[i]] += 1;
	}

	int classVal = -1;
	int classIdx = -1;
	for (i = 0; i < N_CLASSES; i++) {
		if (amounts[i] > classVal) {
			classVal = amounts[i];
			classIdx= i;
		}
	}

	int label[6] = {0,2,3,4,5,6};
	return label[classIdx];
}
