#pragma once


#define _CRT_SECURE_NO_WARNINGS 1

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>


//定义双向链表结构
typedef int LTDataType;
typedef struct ListNode
{
	LTDataType data;
	struct ListNode* prev;
	struct ListNode* next;
}LTNode;


//创建节点
LTNode* LTBuyNode(LTDataType x);

//初始化
//要改变头节点plist
//void LTInit(LTNode** pphead);
//优化版
LTNode* LTInit();

//销毁
//void LTDestroy(LTNode** pphead);
//优化版
void LTDestroy(LTNode* phead);

//尾插
void LTPushBack(LTNode* phead, LTDataType x);

//头插
void LTPushFront(LTNode* phead, LTDataType x);

//判空
bool LTEmpty(LTNode* phead);

//双向链表打印
void LTPrint(LTNode* phead);

//尾删
void LTPopBack(LTNode* phead);

//头删
void LTPopFront(LTNode* phead);

//查找
LTNode* LTFind(LTNode* phead, LTDataType x);

//在pos位置之后插入数据
void LTInsertAfter(LTNode* pos, LTDataType x);

//删除pos位置的节点
void LTErase(LTNode* pos);