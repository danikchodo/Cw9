#include "gauss.h"
#include "math.h"

void row_addition(Matrix *m, Matrix *b, int first_row, int second_row){
	int i;

	for (i=0;i<m->c;i++) m->data[second_row][i] += m->data[first_row][i];
	for (i=0;i<b->c;i++) b->data[second_row][i] += b->data[first_row][i];
}

void row_multiplication(Matrix *m, Matrix *b, int row, double multiplier){
	int i;

	for (i=0;i<m->c;i++) m->data[row][i] *= multiplier;
	for (i=0;i<b->c;i++) b->data[row][i] *= multiplier;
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
			k = i;
			for (j = i + 1; j < mat->r; j++) {
				if (fabs(mat->data[j][i]) > fabs(mat->data[k][i])) k = j;
			}
			if (fabs(mat->data[k][i]) < 0.000000000001) return 1;

			if (k != i) {
				double *tmp = mat->data[i];
				mat->data[i] = mat->data[k];
				mat->data[k] = tmp;

				tmp = b->data[i];
				b->data[i] = b->data[k];
				b->data[k] = tmp;
			}

			factor = 1.0 / mat->data[i][i];
			row_multiplication(mat, b,i, factor);

			for (j = 0; j < mat->r; j++) {
				if (j == i || fabs(mat->data[j][i]) < 0.000000000001) continue;

				factor = -mat->data[j][i];

				row_multiplication(mat, b, i, factor);

				row_addition(mat, b, i, j);

				row_multiplication(mat, b, i, 1.0 / factor);
			}
		}

		return 0;
}
