#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <malloc.h>
#include <math.h>

#define M_PI 3.141592
#define _USE_MATH_DEFINES
#pragma warning(disable:4996)

typedef enum {
	CIRCLE,
	RECTANGLE,
	POLYGON,
	NFIGURE
}shapetype_t;

typedef enum {
	RED,
	GREEN,
	BLUE,
	NCOLOR
}colorset_t;

typedef struct {
	float wight;
	float height;
}Rectangle_t;

typedef struct {
	int numN;
	float sizeLen;
}Polygon_t;

typedef struct {
	float Radius;
}Circle_t;

typedef union {
	Circle_t CirSet;
	Rectangle_t RecSet;
	Polygon_t PolSet;
}shapeset_t;

typedef struct {
	shapetype_t WhichShape;
	colorset_t WhichColor;
	shapeset_t WhichShapeSet;
}shape_t;

float Scircul(float radius) {
	return M_PI * radius * radius;
}
float Srectangle(float wight,float height) {
	return wight * height;
}
float Spolygon(float sizeLen,int numN) {
	return numN*sizeLen* sizeLen/ 4.0f /tanf(M_PI/numN);
}

//10


int main() {
	setlocale(LC_ALL, "Russian");


	FILE* file = fopen("uni_shapes10.bin", "rb");

	fseek(file, 0, SEEK_END);
	long file_size = ftell(file);
	fseek(file, 0, SEEK_SET);
	int elements = file_size / sizeof(shape_t);
	printf("%d\n",elements);

	shape_t* arr = malloc(elements * sizeof(shape_t));

	fread(arr,sizeof(shape_t),elements,file);
	
	int* types = calloc(elements , sizeof(int));
	int* colors = calloc(elements , sizeof(int));
	float* Stypes = calloc(elements , sizeof(float));

	int KolCur = 0;
	int KolRec = 0;
	int KolPol = 0;

	int KolRed = 0;
	int KolGre = 0;
	int KolBlu = 0;

	float SumSCur = 0;
	float SumSRec = 0;
	float SumSPol = 0;

	for (int i = 0;i < elements; i++) {
		shape_t a = arr[i];
		switch (a.WhichShape) {
			case CIRCLE:
				types[i] += 1;
				Stypes[i] += Scircul(a.WhichShapeSet.CirSet.Radius);
				SumSCur += Scircul(a.WhichShapeSet.CirSet.Radius);
				KolCur += 1;
				break;
 			case RECTANGLE:
				types[i] += 2;
				Stypes[i] += Srectangle(a.WhichShapeSet.RecSet.wight, a.WhichShapeSet.RecSet.height);
				SumSRec += Srectangle(a.WhichShapeSet.RecSet.wight, a.WhichShapeSet.RecSet.height);
				KolRec += 1;
				break;
			case POLYGON:
				types[i] += 3;
				Stypes[i] += Spolygon(a.WhichShapeSet.PolSet.sizeLen, a.WhichShapeSet.PolSet.numN);
				SumSPol += Spolygon(a.WhichShapeSet.PolSet.sizeLen, a.WhichShapeSet.PolSet.numN);
				KolPol += 1;
				break;
		}
		switch (a.WhichColor) {
			case RED:
				colors[i] += 1;
				KolRed += 1;
				break;
			case GREEN:
				colors[i] += 2;
				KolGre += 1;
				break;
			case BLUE:
				colors[i] += 3;
				KolBlu += 1;
				break;
		}
	}
	for (int i = 0; i < elements;i++) {
		switch (types[i]) {
		case 1:
			printf("Круг                   ");
			break;
		case 2:
			printf("Прямоугольник          ");
			break;
		case 3:
			printf("Правильный н-угольник* ");
			break;
		}
		switch (colors[i]) {
		case 1:
			printf("Красный  ");
			break;
		case 2:
			printf("Зелёный  ");
			break;
		case 3:
			printf("Синий    ");
			break;
		}
		printf("%f\n",Stypes[i]);
	}
	/*
	for (int i = 0; i < elements; i++) {
		shape_t a = arr[i];
		if (a.WhichShape == POLYGON) {
			printf("numN=%d, sizeLen=%f\n",a.WhichShapeSet.PolSet.numN,a.WhichShapeSet.PolSet.sizeLen);
		}
	}
*/
	printf("\nКоличество кругов: %d\nКоличество прямоугольников: %d\nКоличество правильных н-угольников: %d\n\nКоличество красных фигур:  %d\nКоличество зелёных фигур:  %d\nКоличество синих фигур:  %d\n\nСуммарная площадь кругов: %f\nСуммарная площадь прямоугольников: %f\nСуммарная площадь н-угольников: %f\n",KolCur,KolRec,KolPol,KolRed,KolGre,KolBlu,SumSCur,SumSRec,SumSPol);

	fclose(file);
	free(colors);
	free(types);
	free(Stypes);
	free(arr);
}