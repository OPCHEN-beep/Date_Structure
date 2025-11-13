#pragma once


#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdbool.h>


typedef struct BinaryTreeNode* QDataType;


typedef struct QueueNode
{
	struct QueueNode* next;
	QDataType val;
}QNode;

typedef struct Queue
{
	QNode* phead;
	QNode* ptail;
	int size;
}Queue;

//队列初始化
void QueueInit(Queue* pq);

//队列销毁
void QueueDestroy(Queue* pq);

//队尾插入
void QueuePush(Queue* pq,QDataType x);

//队头删除 
void QueuePop(Queue* pq  );

//获取队头数据
QDataType QueueFront(Queue* pq);

//获取队尾数据
QDataType QueueBack(Queue* pq); 

//队列大小
int QueueSize(Queue* pq);

bool QueueEmpty(Queue* pq);