#include "Tree.h"
#include "Queue.h"


void test01()
{
	BTNode* nodeA = BuyNode('A');
	BTNode* nodeB = BuyNode('B');
	BTNode* nodeC = BuyNode('C');
	BTNode* nodeD = BuyNode('D');
	BTNode* nodeE = BuyNode('E');
	BTNode* nodeF = BuyNode('F');

	nodeA->left = nodeB;
    nodeA->right = nodeC;
    nodeB->left = nodeD;
    nodeC->left = nodeE;
    nodeC->right = nodeF;

	//PreOrder(nodeA);
	//InOrder(nodeA);
	PostOrder(nodeA);
}

int main()
{
	test01();

	return 0;
}