#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>
#include <assert.h>

void Swap(int* x, int* y);

//定义堆结构
typedef int HPDataType;
typedef struct Heap {
	HPDataType* arr;
	int size;    //有效数据个数
	int capaicty;//空间大小
}HP;

//插入排序
//1) 直接插入排序
void InsertSort(int* arr,int n);
//2) 希尔排序
void ShellSort(int* arr, int n);

//选择排序
//1) 直接选择排序
void SelectSort(int* arr, int n);

//快速排序
void QuickSort(int* arr, int left, int right);
//找基准值
int _QuickSort1(int* arr, int left, int right);