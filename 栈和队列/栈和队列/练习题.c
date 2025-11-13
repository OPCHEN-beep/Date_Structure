//练习题1：用队列实现栈
//请你仅使用两个队列实现一个后入先出的栈，并支持普通栈的全部四种操作（push、top、pop和empty）
//实现MyStack类：
//1.void push（int x）：将元素x压入栈顶
//2.int pop（）：移除并返回栈顶元素
//3.int top（）：返回栈顶元素
//4.boolean empty（）：如果栈是空的，返回ture；否则，返回false
#include "Queue.h"

typedef struct
{
	Queue q1;
	Queue q2;
}MyStack;

MyStack* myStackCreate()
{
	MyStack* pst = (MyStack*)malloc(sizeof(MyStack));
	QueueInit(&(pst->q1));
	QueueInit(&(pst->q2));

	return pst;
}

void myStackPush(MyStack* obj, int x)
{
	if (!QueueEmpty(&(obj->q1)))
	{
		QueuePush(&(obj->q1), x);
	}
	else
	{
		QueuePush(&(obj->q2), x);
	}
}

int myStackPop(MyStack* obj)
{
	//不为空前size-1导走，删除最后一个就是栈顶数据
	//假设法
	Queue* empty = &(obj->q1);
	Queue* nonEmpty = &(obj->q2);
	if (!QueueEmpty(&(obj->q1)))
	{
		nonEmpty = &(obj->q1);
		empty = &(obj->q2);
	}

	//不为空前size-1导走，删除最后一个就是栈顶数据
	while (QueueSize(nonEmpty) > 1)
	{
		QueuePush(empty, QueueFront(nonEmpty));
		QueuePop(nonEmpty);
	}

	int top = QueueFront(nonEmpty);
	QueuePop(nonEmpty);

	return top;
}

int myStackTop(MyStack* obj)
{
	if (!QueueEmpty(&(obj->q1)))
	{
		return QueueBack(&(obj->q1));
	}
	else
	{
		return QueueBack(&(obj->q2));
	}
}

bool myStackEmpty(MyStack* obj)
{
	return QueueEmpty(&(obj->q1)) && QueueEmpty(&(obj->q2));
}

void myStackFree(MyStack* obj)
{
	QueueDestroy(&(obj->q1));
	QueueDestroy(&(obj->q2));

	free(obj);
}


//练习2：设计循环队列
//循环队列是一种线性数据结构，操作表现基于FIFO（先进先出）原则并且队尾被连接在队首之后以形成一个循环。它也被称为“环形缓冲器”。
//应该支持如下操作：
//1.MyCircularQueen（k）：构造器，设置队列长度为k。
//2.Front：从对手获取元素，如果队列为空，返回-1。
//3.Rear：获取队尾元素，如果队列为空，返回-1。
//4.deQueue（）：从循环队列中删除一个元素，如果成功删除则返回真。
//5.isEmpty（）：检查循环队列是否为空。
//6.isFull（）：检查循环队列是否已满。
typedef struct
{
	int* a;
	int head;	//指向头
	int tail;	//指向尾的下一个
	int k;
}MyCircularQueue;

MyCircularQueue* myCircularQueueCreate(int k)
{
	MyCircularQueue* obj = (MyCircularQueue*)malloc(sizeof(MyCircularQueue));

	//多开一个解决假溢出问题
	obj->a =(int*) malloc(sizeof(int) * (k + 1));
	obj->head = 0;
	obj->tail = 0;
	obj->k = k;

	return obj;
}

//判空
bool myCircularQueueIsEmpty(MyCircularQueue* obj)
{
	return obj->head == obj->tail;
}

//判满
bool myCircularQueueIsFull(MyCircularQueue* obj)
{
	return (obj->tail + 1) % (obj->k + 1) == obj->head;
}

bool myCircularQueueEnQueue(MyCircularQueue* obj,int value)
{
	if(myCircularQueueIsFull(obj))
		return false;

	obj->a[obj->tail] = value;
	obj->tail++;

	obj->tail %= (obj->k + 1);

	return true;
}

bool myCircularQueueDeQueue(MyCircularQueue* obj)
{
	if (MyCircularQueueIsEmpty(obj))
	{
		return false;
	}
	++obj->head;

	obj->head *= (obj->k + 1);

	return true;
}

//获取队头数据
int myCircularQueueFront(MyCircularQueue* obj)
{
	if (MyCircularQueueIsEmpty(obj))
		return -1;
	else
		return obj->a[obj->head];
}

//取尾
int myCircularQueueRear(MyCircularQueue* obj)
{
	if (MyCircularQueueIsEmpty(obj))
	{
		return -1;
	}
	else
	{
		return obj->a[(obj->tail + obj->k) % (obj->k + 1)];
	}
}