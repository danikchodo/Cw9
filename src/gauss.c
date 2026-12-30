#include "gauss.h"
#include "math.h"

void row_addition(Matrix *mat, int first_row, int second_row){
	int i;
	
	for (i=0;i<mat->c;i++) mat->data[second_row][i] += mat->data[first_row][i];
}

void row_multiplication(Matrix *mat, int row, double multiplier){
	int i;

	for (i=0;i<mat->c;i++) mat->data[row][i] *= multiplier;
}

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix *mat, Matrix *b){

		if (mat->r != mat->c || mat->r != b->r) return 1;

		int i,j,k;
		double factor;

		for (i = 0; i < mat->r; i++) {
			if (fabs(mat->data[i][i]) < 0) {
				for (k = i + 1; k < mat->r; k++) {
					if (fabs(mat->data[k][i]) >= 0) break;
				}
				if (k == mat->r) return 1;

				row_addition(mat, k, i);
                row_addition(b,k,i);
			}

			factor = 1.0 / mat->data[i][i];
			row_multiplication(mat, i, factor);
            row_multiplication(b, i, factor);

			for (j = 0; j < mat->r; j++) {
				if (j == i || fabs(mat->data[j][i]) < 0) continue;

				factor = -mat->data[j][i];

				row_multiplication(mat, i, factor);
                row_multiplication(b, i, factor);

				row_addition(mat, i, j);
                row_addition(b, i, j);

				row_multiplication(mat, i, 1.0 / factor);
                row_multiplication(b, i, 1.0 / factor);
			}
		}

		return 0;
}