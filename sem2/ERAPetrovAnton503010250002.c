#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <malloc.h>
#include <math.h>

#pragma warning(disable:4996)

// 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 
// 0 0 1 1 0 1 0 1 0 0  0  1  0  1  0  

void printArr(int number, int* primes) {
	for (int i = 0; i < number+1;i++) {
		if (i * i <= number) {
			printf("*");
			printf("%d ", i);
		}
		else {
			printf("%.2d ", i);
		}
	}
	printf("\n");
	for (int i = 0; i < number+1;i++) {
		printf("%d  ", primes[i]);
	}
	printf("\n");
}

void CheckASDivisor(int number,int* primes, int* deliteli) {

	for (int i = 2;i*i <= number;i++) {
		if (primes[i] == 1) {
			if (number % i == 0) {
				deliteli[i] = 1;
				if (primes[number / i] == 1) {
					deliteli[number / i] = 1;
				}
			}
		}
	}
	if (primes[number] == 1) {
 		deliteli[number] = 1;
	}
	printf("\nПростые числа:\n");
	printArr(number, primes);
	printf("\nПростые делители:\n");
	printArr(number, deliteli);
	printf("\n");

	printf("\nПростые делители: ");
	for (int i = 0;i <= number;i++) {
		if (deliteli[i]) {
			printf("%d ", i);
		}
	}
}

int main() {
	srand(time(NULL));
	setlocale(LC_ALL, "Russian");
	
	int a=0, b=0;
	while (abs(a) < 2 || abs(b) < 2) {
		printf("Введите чиcла: ");
		scanf("%d", &a);
		scanf("%d", &b);
		printf("\n");
	} 

	if (a < 0) {
		a = abs(a);
	}

	if (b < 0) {
		b = abs(b);
	}

	if (b<a) {
		int c = a;
		a = b;
		b = c;
	}

	int n = rand()%(b-a+1)+a;


	printf("Нижняя граница:%d\nВверхняя граница:%d\nВыбранное случайное число:%d\n",a,b,n);


	int *arr;
	arr = (int*)calloc(n+1,sizeof(int));

	for (int i = 2;i <= n;i++) {
		arr[i]=1;
	}


	for (int i = 2;i*i <= n;i++) {
		if (arr[i]) {
			for (int p = i * i;p <= n;p += i) {
				arr[p] = 0;
			}
		}
	}

	int numOfPrimes = 0;

	for (int i = 0;i <= n;i++) {
		numOfPrimes += arr[i];
	}

	printf("Количество протсых чисел:%d\nЧисла: ", numOfPrimes);

	for (int i = 0;i <= n;i++) {
		if (arr[i]) {
			printf("%d ", i);
		}
	}
	printf("\n");

	int* deliteli = (int*)calloc(n + 1, sizeof(int));

	CheckASDivisor(n,arr,deliteli);

	free(arr);
	free(deliteli);
	return 0;
}