#pragma once

#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <assert.h>
#include <stdint.h>


void PrintArray(int* a, int n);

void Swap(int* p1, int* p2);


//≤Â»Î≈≈–Ú
void InsertSort(int* a, int n);


//√∞≈›≈≈–Ú
void BubbleSort(int* a, int n);


//œ£∂˚≈≈–Ú
void ShellSort(int* a, int n);


//—°‘Ò≈≈–Ú
void SelectSort(int* a, int n);


//øÏÀŸ≈≈–Ú
void QuickSort(int* a, int left, int right);