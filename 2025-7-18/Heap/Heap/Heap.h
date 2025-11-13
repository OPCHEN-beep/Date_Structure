#pragma once


#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <stdbool.h>


//定义堆结构
typedef int HPDataType;
typedef struct Heap
{
	HPDataType* arr;
	int size;		//有效数据个数
	int capacity;	//空间大小
}HP;


//堆的初始化
void HPInit(HP* php);
//堆的销毁
void HPDestroy(HP* php);

//堆的打印
void HPPrint(HP* php);
//交换
void Swap(int* x, int* y);

//入堆
void HPPush(HP* php, HPDataType x);
//向上调整算法
void AdjustUP(HPDataType* arr, int child);

//判空
bool HPEmpty(HP* php);
//出堆
void HPPop(HP* php);
//向下调整算法
void AdjustDown(HPDataType* arr, int parent, int size);

//取堆顶
HPDataType HPTop(HP* php);