#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdbool.h>


//1.移除链表元素
//给你一个链表的头节点 head 和一个整数 val ，请你删除链表中所有满足 Node.val == val 的节点，并返回 新的头节点 。

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode {
    int val;
    struct ListNode* next;
    
};
typedef struct ListNode ListNode;
struct ListNode* removeElements(struct ListNode* head, int val) {
    //创建新链表
    ListNode* newHead, * newTail;
    newHead = newTail = NULL;

    ListNode* pcur = head;
    while (pcur)
    {
        //判断pcur节点的值是否为val
        if (pcur->val != val)
        {
            //尾插
            if (newHead == NULL)
            {
                //链表为空
                newHead = newTail = pcur;
            }
            else
            {
                //链表非空
                newTail->next = pcur;
                newTail = newTail->next;
            }
        }
        pcur = pcur->next;
    }
    if (newTail)
        newTail->next = NULL;
    return newHead;
}



//2.反转一个单链表
//给你单链表的头节点 head ，请你反转链表，并返回反转后的链表。
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode* reverseList(struct ListNode* head) {
    if (head == NULL)
    {
        return head;
    }
    //创建三个指针
    ListNode* n1, *n2, *n3;
    n1 = NULL;
    n2 = head;
    n3 = n2->next;
    while (n2)
    {
        n2->next = n1;
        n1 = n2;
        n2 = n3;
        if (n3)
            n3 = n3->next;
    }
    return n1;
}



//3.给定一个带有头结点 head 的非空单链表，返回链表的中间结点。如果有两个中间结点，则返回第二个中间结点
/*给你单链表的头结点 head ，请你找出并返回链表的中间结点。

如果有两个中间结点，则返回第二个中间结点*/
struct ListNode* middleNode(struct ListNode* head) {
    //创建快慢指针
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}



//4.将两个有序链表合并为一个新的有序链表并返回。新链表是通过拼接给定的两个链表的所有节点组成的
typedef struct ListNode ListNode;
struct ListNode* mergeTwoLists(struct ListNode* list1, struct ListNode* list2) {
    if (list1 == NULL)
    {
        return list2;
    }
    if (list2 == NULL)
    {
        return list1;
    }
    //创建非空链表
    ListNode* newHead, * newTail;
    newHead = newTail = (ListNode*)malloc(sizeof(ListNode));

    //遍历原链表
    ListNode* l1 = list1;
    ListNode* l2 = list2;

    while (l1 != NULL && l2 != NULL)
    {
        if (l1->val < l2->val)
        {
            //l1尾插
            newTail->next = l1;
            newTail = newTail->next;
            l1 = l1->next;
        }
        else
        {
            //l2尾插
            newTail->next = l2;
            newTail = newTail->next;
            l2 = l2->next;
        }
    }
    //l1为空 l2为空
    if (l1)
    {
        newTail->next = l1;
    }
    if (l2)
    {
        newTail->next = l2;
    }
    ListNode* retHead = newHead->next;
    free(newHead);
    newHead = NULL;
    return retHead;
}


//5.判断链表是否为回文结构
// 对于一个链表，请设计一个时间复杂度为O(n),额外空间复杂度为O(1)的算法，判断其是否为回文结构。
//
//给定一个链表的头指针A，请返回一个bool值，代表其是否为回文结构。保证链表长度小于等于900
//解法一：创建数组（大小为900） ， 遍历链表将节点的值依次存储在数组中，若数组为回文结构，则链表为回文结构。
bool chkPalindrome(ListNode* A) {
    // write code here
    int arr[900] = { 0 };
    //遍历链表，将链表中所有节点的值依次存储到数组中
    ListNode* pcur = A;
    int i = 0;
    while (pcur)
    {
        arr[i++] = pcur->val;
        pcur = pcur->next;
    }
    //判断数组是否为回文结构
    int left = 0, right = i - 1;
    while (left < right)
    {
        if (arr[left] != arr[right])
        {
            return false;
        }
        left++;
        right--;
    }
    return true;
}
//解法二：找链表中间节点，将中间节点作为新链表的头节点，翻转链表，
//        遍历原链表和反转后链表节点的值是否相等。
//
//找中间节点
ListNode* middleNode(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}
//翻转链表
ListNode* reverseList(ListNode* head) {
    ListNode* pre = NULL;
    ListNode* cur = head;
    while (cur)
    {
        ListNode* next = cur->next;
        cur->next = pre;
        pre = cur;
        cur = next;
    }
    return pre;
}
bool chkPalindrome(ListNode* A) {
    // write code here
    //1.找到中间节点
    ListNode* mid = middleNode(A);
    //2.翻转以中间节点为头的链表
    ListNode* right = reverseList(A);
    //3.遍历原链表和反转后链表，比较其值
    ListNode* left = A;
    while (right)
    {
        if (left->val != right->val)
        {
            return false;
        }
        left = left->next;
        right = right->next;
    }
    return true;
}



//6.链表分割
//现有一链表的头指针ListNode* phead，给一定值x，编写一段代码将所有小于x的结点排在其余结点之前，
//且不能改变原来的数据顺序，返回重新排列后的链表的头指针。
ListNode* partition(ListNode* phead, int x)
{
    //创建两个带头的空链表
    ListNode* lessHead, *lessTail;
    lessHead = lessTail = (ListNode*)malloc(sizeof(ListNode));
    ListNode* greaterHead, *greaterTail;
    greaterHead = greaterTail = (ListNode*)malloc(sizeof(ListNode));

    ListNode* pcur = phead;
    while (pcur)
    {
        if (pcur->val < x)
        {
            lessTail->next = pcur;
            lessTail = lessTail->next;
        }
        else
        {
            greaterTail->next = pcur;
            greaterTail = greaterTail->next;
        }
        pcur = pcur->next;
    }
    //大链表尾结点的next指针置为NULL（避免死循环）
    greaterTail->next = NULL;
    //大小链表首尾相连
    lessTail->next = greaterHead->next;
    ListNode* ret = lessHead->next;
    free(lessHead);
    free(greaterHead);
    return ret;
}



//7.随机链表的复制
//给你一个长度为 n 的链表，每个节点包含一个额外增加的随机指针 random ，该指针可以指向链表中的任何节点或空节点。
//
//构造这个链表的 深拷贝。 深拷贝应该正好由 n 个 全新 节点组成，其中每个新节点的值都设为其对应的原节点的值。新节点的 next 指针和 random 指针也都应指向复制链表中的新节点，并使原链表和复制链表中的这些指针能够表示相同的链表状态。复制链表中的指针都不应指向原链表中的节点 。
//
//例如，如果原链表中有 X 和 Y 两个节点，其中 X.random-- > Y 。那么在复制链表中对应的两个节点 x 和 y ，同样有 x.random-- > y 。
//
//返回复制链表的头节点。
//
//用一个由 n 个节点组成的链表来表示输入 / 输出中的链表。每个节点用一个[val, random_index] 表示：
//
//val：一个表示 Node.val 的整数。
//random_index：随机指针指向的节点索引（范围从 0 到 n - 1）；如果不指向任何节点，则为  null 。
//你的代码 只 接受原链表的头节点 head 作为传入参数。
typedef struct Node
{
    int val;
    struct Node* next;
    struct Node* random;
}Node;

Node* buyNode(int x)
{
    Node* newnode = (Node*)malloc(sizeof(Node));
    newnode->val = x;
    newnode->next = newnode->random = NULL;

    return newnode;
}

void AddNode(Node* head)
{
    Node* pcur = head;
    while (pcur)
    {
        Node* newnode = buyNode(pcur->val);
        Node* next = pcur->next;
        newnode->next = next;
        pcur->next = newnode;
        pcur = next;
    }
}

void setRandom(Node* head)
{
    Node* pcur = head;
    while (pcur)
    {
        Node* copy = pcur->next;
        if (pcur->random)
        {
            copy->random = pcur->random->next;
        }
        pcur = copy->next;
    }
}

struct Node* copyRandomList(struct Node* head)
{
    if (head == NULL)
    {
        return head;
    }
    //在原链表基础上拷贝结点并插入在原链表中
    AddNode(head);
    //设置random
    setRandom(head);
    //断开新链表
    Node* pcur = head;
    Node* copyHead, * copyTail;
    copyHead = copyTail = pcur->next;
    while (copyTail->next)
    {
        pcur = copyTail->next;
        copyTail->next = pcur->next;
        copyTail = copyTail->next;
    }
    return copyHead;
}