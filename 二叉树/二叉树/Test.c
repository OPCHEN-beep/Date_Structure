#include "Heap.h"

void TestHeap1()
{
	int a[10] = { 4,2,8,1,5,6,9,7 };
	HP hp;
	HPInit(&hp);
	for (size_t i = 0; i < sizeof(a) / sizeof(int); i++)
	{
		HPPush(&hp, a[i]);
	}

	int i = 0;

	while (!HPEmpty(&hp))
	{
		//printf("%d ", HPTop(&hp));
		a[i++] = HPTop(&hp);
		HPPop(&hp);
	}
	printf("\n");

	//找出最大的前k个
	//int k = 0;
	//scanf("%d", &k);
	//while (k--)
	//{
	//	printf("%d ", HPTop(&hp));
	//	HPPop(&hp);
	//}
	//printf("\n");

	HeapDestroy(&hp);
}

//堆排序	时间复杂度：O(N*logN)
void HeapSort(int* a, int n)
{
	//建堆
	//降序建小堆
	//升序建大堆
	// 向上调整算法：
	//for (int i = 1; i < n; i++)
	//{
	//	AdjustUp(a, i);
	//}
	//	向下调整算法建堆： O(N)
	for (int i = (n - 1 - 1) / 2; i >= 0; i--)
	{
		AdjustDown(a, n, i);
	}

	int end = n - 1;
	//小堆
	while (end > 0)
	{
		Swap(&a[0], &a[end]);
		AdjustDown(a, end, 0);
		--end;
	}
}

void TestHeap2()
{
	int a[] = { 4,2,8,1,5,6,9,7,2,7,9 };
	HeapSort(a, sizeof(a) / sizeof(int));

}
void CreateNDate()
{
	//造数据
	int n = 100000;
	srand(time(0));
	const char* file = "data.txt";
	FILE* fin = fopen(file, "w");
	if (fin == NULL)
	{
		perror("fopen error");
		return;
	}

	for (int i = 0; i < n; ++i)
	{
		int x = (rand() + i % 1000000);	//+i可使数据重复量大大减少
		fprintf(fin, "%d\n", x);
	}

	fclose(fin);
}

void TestHeap03()
{
	int k;
	printf("请输入k>:");
	scanf("%d", &k);
	int* kminheap = (int*)malloc(sizeof(int) * k);
	if (kminheap == NULL)
	{
		perror("malloc fail!"); 
		return;
	}

	//读前k个数
	const char* file = "data.txt";
	FILE* fout = fopen(file, "r");
	if (fout == NULL)
	{
		perror("fopen error");
		return;
	}

	//读取文件中前k个数
	for (int i = 0; i < k; i++)
	{
		fscanf(fout,"%d", &kminheap[i]);
	}

	//建一个k个数的小堆
	for (int i = (k - 1 - 1) / 2; i >= 0; i--)
	{
		AdjustDown(kminheap, k, i);
	}

	//读取剩下的N-K个数
	int x = 0;
	while (fscanf(fout,"%d", &x) > 0)
	{
		if (x > kminheap[0])
		{
			kminheap[0] = x;
			AdjustDown(kminheap, k, 0);
		}
	}
	
	printf("最大的前%d个数:",k);
	for (int i = 0; i < k; i++)
	{
		printf("%d ", kminheap[i]);
	}
	printf("\n");
}

typedef int BTDataType;
typedef struct BinaryTreeNode
{
	BTDataType data;
	struct BinaryTreeNode* left;
	struct BinaryTreeNode* right;
}BTNode;

BTNode* BuyNode(int x)
{
	BTNode* node = (BTNode*)malloc(sizeof(BTNode));
	if (node == NULL)
	{
		perror("malloc fail");
		return NULL;
	}

	node->data = x;
	node->left = NULL;
	node->right = NULL;
}

BTNode* CreatBinaryTree()
{
	BTNode* node1 = BuyNode(1);
	BTNode* node2 = BuyNode(2);
	BTNode* node3 = BuyNode(3);
	BTNode* node4 = BuyNode(4);
	BTNode* node5 = BuyNode(5);
	BTNode* node6 = BuyNode(6);

	node1->left = node2;
	node1->right = node4;
	node2->left = node3;
	node4->left = node5;
	node4->right = node6;

	return node1;
}

//前序遍历
void PrevOrder(BTNode* root)
{
	if (root == NULL)
	{
		printf("N\n");
		return;
	}

	printf("%d ", root->data);
	PrevOrder(root->left);
	PrevOrder(root->right);
}

//中序遍历
void InOrder(BTNode* root)
{
	if (root == NULL)
	{
		printf("N\n");
		return;
	}

	InOrder(root->left);
	printf("%d ", root->data);
	InOrder(root->right);
}

int size = 0;
int TreeSize(BTNode* root)
{
	if (root == NULL)
		return 0;
	else
		++size;

	TreeSize(root->left);
	TreeSize(root->right);

	return size;
}
//int TreeSize(BTNode* root)
//{
//	return root == NULL ? 0 :
//		TreeSize(root->left) + TreeSize(root->right) + 1;
//}

int TreeLeafSize(BTNode* root)
{
	if (root == NULL)
		return 0;

	if (root->left == NULL && root->right == NULL)
		return 1;

	return TreeLeafSize(root->left)
		+ TreeLeafSize(root->right);
}
int TreeHeight(BTNode* root)
{
	if (root == NULL)
		return 0;

	int leftHeight = TreeHeight(root->left);
	int rightHeight = TreeHeight(root->right);

	return leftHeight > rightHeight ?
		leftHeight + 1 : rightHeight + 1;
}

//int main()
//{
//	BTNode* root = CreatBinaryTree();
//	PrevOrder(root);
//	printf("\n");
//
//	InOrder(root);
//	printf("\n");
//	size = 0;
//	printf("TreeSize:%d\n", TreeSize(root));
//	printf("TreeLeafSize:%d\n", TreeLeafSize(root));
//
//	return 0;
//}


//搜索二叉树：左子树比根小，右子树比根大


//练习题1：单值二叉树
//题目：如果二叉树每个节点都具有相同的值，那么该二叉树就是单值二叉树。
//		只有给定的树是单值二叉树时，才返回true；否则返回false。
bool isUnivalTree(BTNode* root)
{
	if (root == NULL)
		return true;

	if (root->left && root->left->data != root->data)
		return false;

	if (root->right && root->right->data != root->data)
		return false;

	return isUnivalTree(root->left)
		&& isUnivalTree(root->right);
}


//练习题2：二叉树第k层节点个数
int TreeLevelKSize(BTNode* root, int k)
{
	if (root == NULL)
	{
		return 0;
	}

	if (k == 1)
	{
		return 1;
	}

	//子问题
	return TreeLevelKSize(root->left, k - 1)
		+ TreeLevelKSize(root->right, k - 1);
}


//二叉树查找值为x的节点
BTNode* TreeFind(BTNode* root, BTDataType x)
{
	if (root == NULL)
		return NULL;

	if (root->data == x)
		return root;

	BTNode* ret1 = TreeFind(root->left, x);
	if (ret1)
		return ret1;

	BTNode* ret2 = TreeFind(root->right, x);
	if (ret2)
		return ret2;

	return NULL;
}

//int main()
//{
//	BTNode* root = CreatBinaryTree();
//	PrevOrder(root);
//	printf("\n");
//
//	InOrder(root);
//	printf("\n");
//	size = 0;
//	printf("TreeSize:%d\n", TreeSize(root));
//	printf("TreeLeafSize:%d\n", TreeLeafSize(root));
//	printf("TreeLevelKSize:%d\n", TreeLevelKSize(root,3));
//
//	return 0;
//}


//练习题：检查两颗数是否相同
bool isSameTree(BTNode* p, BTNode* q)
{
	if (p == NULL && q == NULL)
		return true;

	//其中一个为空,另一个不为空
	if (p == NULL || q == NULL)
		return false;

	if (p->data != q->data)
		return false;

	return isSameTree(p->left, q->left)
		&& isSameTree(p->right, q->right);
}


//练习题：对称二叉树
//给一个二叉树的根节点root，检查它是否轴对称
bool _isSymmetric(BTNode* q, BTNode* p)
{

}

bool isSymmetric(BTNode* root)
{
	return _isSymmetric(root->left, root->right);
}


//练习题：二叉树的前序遍历
//给你二叉树的根节点root，返回它节点值的前序遍历
int TreeSize(BTNode* root)
{
	return root == NULL ? 0 : TreeSize(root->left) + TreeSize(root->right) + 1;
}

void preOrder(BTNode* root, int* a, int* pi)
{
	if (root == NULL)
		return;

	a[(*pi)++] = root->data;
	preOrder(root->left, a, pi);
	preOrder(root->right, a, pi);
}

//输出型参数
int* preorderTraversal(BTNode* root, int* returnSize)
{
	*returnSize = TreeSize(root);
	int* a = (int*)malloc(sizeof(int) * (*returnSize));
	preOrder(root, a, 0);

	return a;
}


//练习题：另一颗树的子树
//给你两棵二叉树root和subRoot，检验root中是否包含和subRoot具有相同结构和节点值的字数。
//如果存在，返回true；否则，返回false
//二叉树tree的一颗字数包括tree的某个节点和这个节点的所有后代节点。tree也可以看做它自身的一棵子树。
bool isSubtree(BTNode* root, BTNode* subRoot)
{
	if (root == NULL)
	{
		return false;
	}

	if (root->data == subRoot->data && isSameTree(root, subRoot))
		return true;

	return isSubtree(root->left,subRoot) || isSubtree(root->right,subRoot);
}


//练习：二叉树遍历
//读入用户输入的一串先序遍历字符串，根据此字符串建立一个二叉树(以指针方式存储)。
//例如如下的先序遍历字符串：ABC##DE#G##f###其中的“#”表示对的是空格，空格字符代表空树。
//建立此二叉树后，再对二叉树进行中序遍历并输出遍历结果。
typedef struct BinTreeNode
{
	struct BinTreeNode* left;
    struct BinTreeNode* right;
    char data;
}BTNode;

BTNode* CreateTree(char* pre, int* pi)
{
	if (pre[*pi] == '#')
	{
		(*pi)++;
        return NULL;
	}

    BTNode* root = (BTNode*)malloc(sizeof(BTNode));
	root->data = pre[(*pi)++];
	root->left = CreateTree(pre, pi);
	root->right = CreateTree(pre, pi);
	return root;
}

void InOrder(BTNode* root)
{
	if (root == NULL)
		return;

	InOrder(root->left);
	printf("%c ", root->data);
	InOrder(root->right);
}

//int main()
//{
//	char a[100];
//    scanf("%s", a);
//    int i = 0;
//    BTNode* root = CreateTree(a, &i);
//    InOrder(root);
//
//    return 0;
//}


//二叉树的销毁
void TreeDestroy(BTNode* root)
{
	if (root == NULL)
	{
		return;
	}

	TreeDestroy(root->left);
	TreeDestroy(root->right);
	free(root);

}

#include "Queue.h"

//层序遍历(一种标准的深度优先遍历算法)
void TreeLevelOrder(BTNode* root)
{ 
	Queue q;
	QueueInit(&q);
	if(root)
		QueuePush(&q, root);

	while (!QueueEmpty(&q))
	{
		BTNode* front = QueueFront(&q);
		QueuePop(&q);

		printf("%d ", front->data);

		if (front->left)
			QueuePush(&q, front->left);

		if(front->right)
			QueuePush(&q, front->right);
	}
}


//判断是否是完全二叉树
int TreeComplete(BTNode* root)
{ 
	Queue q;
	QueueInit(&q);
	if (root)
		QueuePush(&q, root);

	while (!QueueEmpty(&q))
	{
		BTNode* front = QueueFront(&q);
		QueuePop(&q);

		//遇到第一个空，就可以开始判断，如果队列中剩余的节点不是空，则不是完全二叉树
		if (front == NULL)
		{
			break;
		}

		QueuePush(&q, front->left);
		QueuePush(&q, front->right);
	}

	while (!QueueEmpty(&q))
	{
		BTNode* front = QueueFront(&q);
		QueuePop(&q);

		//如果有非空的节点，则不是完全二叉树
		if (front)
		{
			QueueDestroy(&q);
			return false;
		}
	}
	QueueDestroy(&q);
	return true;
}