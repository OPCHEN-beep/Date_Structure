#pragma once
#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

//定义动态顺序表的结构
typedef int SLTDataType;
typedef struct SeqList
{
	SLTDataType* arr;		//存储数据
	int size;				//有效数据个数
	int capacity;			//空间大小
}SL;

//打印顺序表
void SLPrint(SL* ps);

//顺序表初始化
void SLTInit(SL* ps);

//尾插
void SLPushBack(SL* ps, SLTDataType x);

//头插
void SLPushFront(SL* ps, SLTDataType x);

//尾删
void SLPopBack(SL* ps);

//头删
void SLPopFront(SL* ps);

//查找元素
int SLFind(SL* ps, SLTDataType x);

//在指定位置之前插入元素
void SLInsert(SL* ps, int pos, SLTDataType x);

//删除pos位置的元素
void SLErase(SL* ps, int pos);

//销毁顺序表	
void SLDestroy(SL* ps);