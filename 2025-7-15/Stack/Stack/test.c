#include "Stack.h"


void test01()
{
	ST st;
	STInit(&st);

	STPush(&st, 1);
	STPush(&st, 2);
	STPush(&st, 3);
	STPush(&st, 4);

	printf("size:%d\n", STSize(&st));

	while (!STEmpty(&st))
	{
		//取栈顶
		STDataType top = STTop(&st);
		printf("%d ", top);
		//出栈
		STTop(&st);
	}
	printf("\n");

	STDestroy(&st);
}


int main()
{
	test01();

	return 0;
}


//OJ练习题：有效的括号
//给定一个只包括 '('，')'，'{'，'}'，'['，']' 的字符串 s ，判断字符串是否有效。
//
//有效字符串需满足：
//
//左括号必须用相同类型的右括号闭合。
//左括号必须以正确的顺序闭合。
//每个右括号都有一个对应的相同类型的左括号。

bool isValid(char* s) {
    //借助数据结构 —— 栈
    ST st;
    STInit(&st);
    char* pi = s;
    while (*pi != '\0')
    {
        //左括号入栈
        if (*pi == '(' || *pi == '[' || *pi == '{')
        {
            STPush(&st, *pi);
        }
        else
        {
            //右括号 —— 取栈顶，比较，匹配则出栈，不匹配直接返回false
            //栈不为空才能取栈顶
            if (STEmpty(&st))
            {
                STDestroy(&st);
                return false;
            }
            char top = STTop(&st);
            if ((top == '(' && *pi != ')')
                || (top == '[' && *pi != ']')
                || (top == '{' && *pi != '}'))
            {
                STDestroy(&st);
                return false;
            }
            //本次是匹配 —— 出栈
            STPop(&st);
        }
        pi++;
    }
    //判断栈是否为空，为空则为有效，非空则为无效
    bool ret = STEmpty(&st) ? true : false;
    STDestroy(&st);
    return ret;
}