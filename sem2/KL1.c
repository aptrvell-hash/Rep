// Политех. Примат. Решение второго задания для первого урока 2го семестра
// Увазатели. Обработка массивов через функцию

#include <stdio.h>
#include <locale.h>
#include <malloc.h>

// для проверки утечки памяти
#define _CRTDBG_MAP_ALLOC 
#include <crtdbg.h>

#pragma warning(disable:4996)

#define ArrSize 5

int* PlusArr(int* aLArr1, int* aLArr2, int aSize) {
    int* pLRes = (int*)malloc(ArrSize * sizeof(int));  // выделение памяти

    if (pLRes) {  // обязательная проверка
        for (int i = 0; i < aSize; i++) {
            *(pLRes + i) = *(aLArr1 + i) + *(aLArr2 + i);
        }
    }

    return pLRes;
}         // PlusArr;

void main() {

    // проверка утечек памяти
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_FILE);
    _CrtSetReportFile(_CRT_WARN, _CRTDBG_FILE_STDOUT);

    system("chcp 1251");
    setlocale(LC_ALL, "Russian");

    //сложение массивов ЗАДАНИЕ 2
    printf("\nСЛОЖЕНИЕ массивов  - ЗАДАНИЕ2 :\n");
    int aArr1[ArrSize], aArr2[ArrSize];
    for (int i = 0; i < ArrSize; i++) {
        *(aArr1 + i) = i + 2;  // возможное заполнение значений
        *(aArr2 + i) = i * 2;
    }

    // печать
    printf("Массив1: ");
    for (int i = 0; i < ArrSize; i++) {
        printf("%d  ", *(aArr1 + i));
    }
    printf("\nМассив2: ");
    for (int i = 0; i < ArrSize; i++) {
        printf("%d  ", *(aArr2 + i));
    }

    // вызов функции и получение указателя на новый (созданный в функции) массив
    int* ResArr = PlusArr(aArr1, aArr2, ArrSize);

    // сообщение с применением функции количества элементов в динамическом массиве
    printf("\nВозврат, массив ResArr размер: %u элементов %u\n", _msize(ResArr), _msize(ResArr) / sizeof(int));

    if (ResArr) {
        printf("\nРезультат: ");
        for (int i = 0; i < ArrSize; i++) {
            printf("%d  ", *(ResArr + i));
        }
    }
    else {
        exit(1);
    }

    int* ResArrSave = ResArr; // запомнили на случай утери ResArr после realloc()
    int nNewArrSize = (ArrSize + 1) * sizeof(int); // новый нужный размер в байтах

    // в классе мы рассматривали немного другой сопосб сохранения указателя - можно проверить через него
    ResArr = (int*)realloc(ResArr, nNewArrSize);
    printf("\nИзменен размер ResArr на: %u элементов %u\n", _msize(ResArr), _msize(ResArr) / sizeof(int));

    if (ResArr) {
        printf("\nРезультат: ");
        for (int i = 0; i < ArrSize; i++) {
            printf("%d  ", *(ResArr + i));
        }
    }
    else {
        free(ResArrSave);  // освобождаем, ошибка произошла - но указатель сохранился
        exit(1);
    }

    int nSum = 0;
    for (int i = 0; i < ArrSize; i++) {
        nSum = nSum + *(ResArr + i);
    }
    *(ResArr + ArrSize) = nSum;

    printf("\nСумма SUM:  %d  ", nSum);

    free(ResArr);

    return 0;
}