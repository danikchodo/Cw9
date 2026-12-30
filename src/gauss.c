#include "gauss.h"

void row_addition(Matrix *mat, int first_row, int second_row){
	int i;

	for (i=0;i<m->c;i++) m->data[second_row][i] = m->data[first_row][i];
}

void row_multiplication(Matrix *m, int row, double multiplier){
	int i;

	for (i=0;i<m->c;i++) m->data[row][i] *= multiplier;
}
/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix *mat, Matrix *b){
    /**
  	 * Tutaj należy umieścić właściwą implemntację.
		 */

		return 0;
}

