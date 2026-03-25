#include "predict_batch.hpp"

int label[6] = {0,2,3,4,5,6};

void predict(long long int input[200][6], int size, int output[200]){
#pragma HLS INTERFACE s_axilite port=return bundle=CRTL_BUS
#pragma HLS INTERFACE s_axilite port=size bundle=CRTL_BUS
#pragma HLS INTERFACE bram port=output
#pragma HLS INTERFACE bram port=input


	int pred_i=0;

	for (pred_i=0;pred_i<size;pred_i++){
		int i=0,j=0,k=0,l=0,r=0;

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
				int input_temp = input[pred_i][j];
				kernel += vectors[i][j] * (*(float*)&input_temp);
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

		output[pred_i] = label[classIdx];
	}

}


//void predict(float input[200][6], int size, int output[200]){
//#pragma HLS INTERFACE s_axilite port=size bundle=CRTL_BUS
//#pragma HLS INTERFACE bram port=output
//#pragma HLS INTERFACE bram port=input
//
//
//	int pred_i=0;
//
//	for (pred_i=0;pred_i<size;pred_i++){
//		int i=0,j=0,k=0,l=0,r=0;
//
//		float kernels[N_VECTORS];
//		float kernel;
//
//		int starts[N_ROWS];
//		int start;
//
//		int ends[N_ROWS];
//
//		float decisions[N_INTERCEPTS];
//		float tmp;
//
//		int votes[N_INTERCEPTS];
//		int amounts[N_CLASSES];
//
//		for(i = 0; i < N_VECTORS; i++){
//			kernel = 0.;
//			for (j = 0; j < N_FEATURES; j++) {
//				kernel += vectors[i][j] * input[pred_i][j];
//			}
//			kernels[i] = kernel;
//		}
//
//		starts[0] = 0;
//		for (i = 1; i < N_ROWS; i++) {
//			starts[i] = starts[i-1] +weights[i-1];
//
//		}
//
//		for (i = 0; i < N_ROWS; i++) {
//			ends[i] = weights[i] + starts[i];
//		}
//
//		for (i = 0; i < N_INTERCEPTS; i++) {
//			votes[i] = 0;
//		}
//		r=0;
//		for(i=0;i<N_ROWS;i++){
//			for(j=i+1;j<N_ROWS;j++){
//
//				tmp=0;
//				int si = starts[i];
//				int sj = starts[j];
//				for(k=0;k<weights[i];k++){
//					tmp += coefficients[j-1][si+k] * kernels[si+k];
//				}
//				for(k=0;k<weights[j];k++){
//					tmp += coefficients[i][sj+k] * kernels[sj+k];
//				}
//
//				tmp -= intercepts[r];
//				decisions[r] = tmp;
//				if (decisions[r]>0){
//					++votes[i];
//				}
//				else{
//					++votes[j];
//				}
//				r++;
//			}
//		}
//
////		for (i = 0, r = 0, l = N_ROWS; i < l; i++) {
////			for (j = i + 1; j < l; j++) {
////				tmp = 0.;
////				for (k = starts[j]; k < ends[j]; k++) {
////					tmp += kernels[k] * coefficients[i][k];
////				}
////				for (k = starts[i]; k < ends[i]; k++) {
////					tmp += kernels[k] * coefficients[j - 1][k];
////				}
////				decisions[r] = tmp + intercepts[r];
////				r = r + 1;
////			}
////		}
//
//
////		for (i = 0, r = 0, l = N_ROWS; i < l; i++) {
////			for (j = i + 1; j < l; j++) {
////				votes[r] = decisions[r] > 0 ? i : j;
////				r = r + 1;
////			}
////		}
//
//		int vote_max_idx =0;
//		for(i=0;i<N_CLASSES;i++){
//			if(votes[i]>votes[vote_max_idx]){
//				vote_max_idx = i;
//			}
//		}
//
////		for (i = 0, l = N_CLASSES; i < l; i++) {
////			amounts[i] = 0;
////		}
////		for (i = 0; i < N_INTERCEPTS; i++) {
////			amounts[votes[i]] += 1;
////		}
////
////		int classVal = -1;
////		int classIdx = -1;
////		for (i = 0; i < N_CLASSES; i++) {
////			if (amounts[i] > classVal) {
////				classVal = amounts[i];
////				classIdx= i;
////			}
////		}
//
//		output[pred_i] = vote_max_idx;
//	}
//
//}
