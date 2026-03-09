#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <malloc.h>
#include <math.h>

#define sizeofa 7
#define sizeofb 7


#pragma warning(disable:4996)

void Full(int* Ar1,int N1,int* ArNew) {
	for (int i = 0; i < N1;i++) {
		ArNew[i] = Ar1[i];
	}
}

void SummAr(int* Ar3,int* ArLess,int NLess) {
	for (int i = 0;i < NLess;i++) {
		Ar3[i] += ArLess[i];
	}
}

int SummOfEl(int* Ar3,int N1) {
	int summ = 0;
	for (int i = 0;i < N1;i++) {
		summ += Ar3[i];
	}
	return summ;
}

int* PlusArr(int Ar1[],int Ar2[],int N1,int N2,int* pN3) {
	if (N1>N2) {
		int* Ar3 = (int*)calloc(sizeof(int), N1);
		Full(Ar1, N1, Ar3);
		SummAr(Ar3,Ar2,N2);
		Ar3 = realloc(Ar3, N1 + 1);
		Ar3[N1] = SummOfEl(Ar3,N1);
		return Ar3;
	}

	else {
		int* Ar3 = (int*)calloc(sizeof(int) , N2);
		Full(Ar2, N2, Ar3);
		SummAr(Ar3, Ar1, N1);
		Ar3 = realloc(Ar3, N2 + 1);
		Ar3[N1] = SummOfEl(Ar3, N2);
		return Ar3;
	}

	

}
void printArr(int number, int* Arr) {
	for (int i = 0; i < number + 1;i++) {
		printf("%d  ", Arr[i]);
	}
	printf("\n");
}




int main() {
	setlocale(LC_ALL, "Russian");

	int Ar1[sizeofa] = { 0 };
	int Ar2[sizeofb]{ 0
	}

	for (int i = 0;i < sizeofa;i++) {
		Ar1[i] = 1 + 2 * i;
	}
	for (int i = 0;i < sizeofa;i++) {
		Ar2[i] = i*2;
	}

	int N3 = 0;
	int* pN3 = &N3;
	if (sizeofa> sizeofb) {
		printArr(sizeofa+1,PlusArr(Ar1,Ar2,sizeofa,sizeofb,pN3));
	}
	else {
		printArr(sizeofb + 1, PlusArr(Ar1, Ar2, sizeofa, sizeofb, pN3));
	}
	
	return 0;
}