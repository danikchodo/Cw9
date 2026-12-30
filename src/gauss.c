#include "gauss.h"
#include "math.h"

void row_addition(Matrix *mat, Matrix *b, int first_row, int second_row){
	int i;
	
	for (i=0;i<mat->c;i++) mat->data[second_row][i] += mat->data[first_row][i];
	for (i=0;i<b->c;i++) b->data[second_row][i] += b->data[first_row][i];
}

void row_multiplication(Matrix *mat, Matrix *b, int row, double multiplier){
	int i;

	for (i=0;i<mat->c;i++) mat->data[row][i] *= multiplier;
	for (i=0;i<b->c;i++) b->data[row][i] *= multiplier;
	
}

#define SMALL_DBL 1e-24

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix *mat, Matrix *b){

		if (mat->r != mat->c || mat->r != b->r) return 1;

		int i,j,k;
		double factor;

		for (i = 0; i < mat->r; i++) {
			if (fabs(mat->data[i][i]) < SMALL_DBL) {
				for (k = i + 1; k < mat->r; k++) {
					if (fabs(mat->data[k][i]) >= SMALL_DBL) break;
				}
				if (k == mat->r) return 1;

				row_addition(mat, b, k, i);
			}

			factor = 1.0 / mat->data[i][i];
			row_multiplication(mat, b, i, factor);

			for (j = 0; j < mat->r; j++) {
				if (j == i || fabs(mat->data[j][i]) < SMALL_DBL) continue;

				factor = -mat->data[j][i];

				row_multiplication(mat, b, i, factor);

				row_addition(mat, b, i, j);

				row_multiplication(mat, b, i, 1.0 / factor);
			}
		}

		return 0;
}