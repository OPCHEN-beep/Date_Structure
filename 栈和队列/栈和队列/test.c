#include "Stack.h"

//访问栈的所有元素
//int main()
//{
//	ST s;
//	STInit(&s);
//	STPush(&s, 1);
//	STPush(&s, 2);
//
//	STPush(&s, 3);
//	STPush(&s, 4);
//
//	while (!STEmpty(&s))
//	{
//		printf("%d ", STTop(&s));
//		STTop(&s);
//	}
//
//	STDestory(&s);
//
//	return 0;
//}


//给定一个只包括'(',  ')'  ,  '{'  ,  '}'  ,  '['  ,  ']'的字符串s，判断字符串是否有效。
//有效字符串需满足：
//1.左括号必须用相同类型的右括号闭合。
//2.左括号必须以正确的顺序闭合。
//3.每个右括号都有一个对应的相同类型的左括号。
//思路：
//1.左括号入栈
//2.右括号，出栈顶左括号匹配
// 
//typedef char STDataType;
bool isValid(char* s)
{
	ST st;
	STInit(&st);
	while (*s)
	{
		//左括号入栈
		if (*s == '(' || *s == '[' || *s == '{')
		{
			STPush(&st, *s);
		}
		else//右括号取栈顶左括号尝试匹配
		{
			if (STEmpty(&st))
			{
				return false;
			}

			char top = STTop(&st);
			STPop(&st);

			if ((top == '(' && *s == ')')
				|| (top == '[' && *s == ']')
				||(top == '{' && *s == '}'))
			{
				return false;
			}
		}

		++s;
	}

	//栈不为空，说明左括号比右括号多，数量不匹配
	bool ret = STEmpty(&st);
	STDestory(&st);

	return ret;
}  



#include "Queue.h"

//int main()
//{
//	Queue q;
//	QueueInit(&q);
//
//	QueuePush(&q, 1);
//	QueuePush(&q, 2);
//	printf("%d ", QueueFront(&q));
//	QueuePop(&q);
//
//	QueuePush(&q, 3);
//	QueuePush(&q, 4);
//
//	while (!QueueEmpty(&q))
//	{
//		printf("%d ", QueueFront(&q));
//		QueuePop(&q);
//	}
//	printf("\n");
//
//	return 0;
//}

