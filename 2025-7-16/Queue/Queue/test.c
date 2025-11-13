#include "Queue.h"


void test01()
{
    Queue q;
	QueueInit(&q);

	QueuePush(&q, 1);
	QueuePush(&q, 2);
	QueuePush(&q, 3);
	QueuePush(&q, 4);
	
	//QueuePop(&q);

	printf("∂”Õ∑£∫%d\n", QueueFront(&q));
	printf("∂”Œ≤£∫%d\n", QueueBack(&q));
}

int main()
{


	return 0;
}