#include "gauss.h"
#include "stdio.h"

void row_addition(Matrix *mat, int first_row, int second_row){
	int i;
	
	for (i=0;i<mat->c;i++) {
		mat->data[second_row][i] += mat->data[first_row][i];
	}
}

void row_subtraction(Matrix *mat, int first_row, int second_row){
	int i;

	for (i=0;i<mat->c;i++) {
		mat->data[second_row][i] -= mat->data[first_row][i];
	}
}

void row_multiplication(Matrix *mat, int row, double multiplier){
	int i;

	for (i=0;i<mat->c;i++){
		mat->data[row][i] *= multiplier;
	}
}
/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix *mat, Matrix *b){

		return 0;
}