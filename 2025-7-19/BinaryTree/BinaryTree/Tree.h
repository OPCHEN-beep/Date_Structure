#pragma once
#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#include <assert.h>
#include <stdbool.h>


//定义二叉树节点结构
typedef char BTDataType;
typedef struct BinaryTreeNode
{
	BTDataType data;
	struct BinaryTreeNode* left;
	struct BinaryTreeNode* right;
}BTNode;


//创建二叉树节点
BTNode* BuyNode(char x);

//前序遍历---根左右
void PreOrder(BTNode* root);

//中序遍历---左根右
void InOrder(BTNode* root);

//后序遍历---左右根
void PostOrder(BTNode* root);

//二叉树结点个数
//int BinaryTreeSize(BTNode* root, int* psize);
int BinaryTreeSize(BTNode* root);

//二叉树叶子节点个数---既没有左孩子也没有右孩子
int BinartTreeLeafSize(BTNode* root);
//二叉树第k层结点个数
int BinaryTreeLevelKSize(BTNode* root, int k);
//二叉树的深度/高度
int BinaryTreeDepth(BTNode* root);
//二叉树查找值为x的结点
BTNode* BinaryTreeFind(BTNode* root, BTDataType x);
//二叉树销毁
void BinaryTreeDestroy(BTNode** root);

//层序遍历
void LevelOrder(BTNode* root);

//判断是否为完全二叉树
bool BinaryTreeComplete(BTNode* root);