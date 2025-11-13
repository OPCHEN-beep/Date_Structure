#pragma once



#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>


//定义栈的结构
typedef int STDataType;
typedef struct Stack
{
	int* arr;
	int top;//指向栈顶的位置 --- 正好为栈的有效数据个数
	int capacity;//栈的容量
}ST;

//初始化
void STInit(ST* ps);

//销毁
void STDestroy(ST* ps);

//判空
bool STEmpty(ST* ps);

//入栈 -- 栈顶
void STPush(ST* ps, STDataType x);
//出栈 -- 栈顶
void STPop(ST* ps);

//取栈顶元素
STDataType STTop(ST* ps);

//获取栈中有效元素个数
int STSize(ST* ps);