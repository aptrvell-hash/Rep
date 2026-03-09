#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <malloc.h>

typedef int binary_op_t(int sk, int ak);

#pragma warning(disable:4996)

void Fill(int* Arr,int lenght) {
	for (int i = 0;i < lenght;i++) {
		Arr[i] = (rand() % 21) - 10;
	}
}

void Print(int* Arr, int lenght) {
	for (int i = 0;i < lenght;i++) {
		printf("%i ", Arr[i]);
	}
	printf("\n");
}


int BinarySum(int sk, int ak) {
	return sk+ak;
}

int BinaryMax(int sk, int ak) {
	if (sk<ak) {
		return ak;
	}
	else {
		return sk;
	}
}

int BinaryNeg(int sk, int ak) {
	if (ak < 0) {
		return sk + 1;
	}
	else {
		return sk;
	}
}

int Accumulate(int const a[],int n, int s0, binary_op_t* op) {
	for (int i = 0;i < n;i++) {
		s0 = op(s0, a[i]);
	}
	return s0;
}

struct BinaryXXX {
	char text[8];
	binary_op_t* func;
	int s0;
};

int main() {
	setlocale(LC_ALL, "Russian");
	int lenght = 1;
	do{
		if (lenght <= 0) {
			printf("Некорректное число\n");
		}
		printf("Введите положительное число: ");
		scanf("%i",&lenght);
	} while (lenght <= 0);

	int* Arr = (int*)malloc(lenght * sizeof(int)); 

	Fill(Arr, lenght);

	Print(Arr,lenght);


	struct BinaryXXX Operator[3] = {
		{"Sum: ",BinarySum,  0},
		{"Max: ",BinaryMax,-10},
		{"Neg: ",BinaryNeg,  0}
	};

	for (int i = 0;i < 3;i++) {
		printf("%s%d ",Operator[i].text,Accumulate(Arr, lenght, Operator[i].s0, Operator[i].func));
	}

	free(Arr);

	return 0;
}