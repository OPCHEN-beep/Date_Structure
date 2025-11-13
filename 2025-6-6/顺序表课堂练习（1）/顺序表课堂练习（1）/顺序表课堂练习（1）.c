#include "SeqList.h"


//经典例题：轮转数组
//给定一个整数数组nums，将数组中的元素向右轮转k个位置，其中k是非负数
//思路1：创建临时数组tmp，和原数组大小一致，先将tmp后k个数据依次放入到tmp数组中，再将剩下的数据依次放入到tmp
void rotate1(int* nums, int numsSize, int k)
{
	while (k--)
	{
		//向右轮转一次
		//保存数组最后一个位置的数据
		int tmp = nums[numsSize - 1];
		for (int i = numsSize - 1; i > 0; i--)
		{
			nums[i] = nums[i - 1];
		}
		nums[0] = tmp;
	}
}
//思路2：三次逆置
void my_reverse(int* nums, int left, int right)
{
	while (left < right)
	{
		//交换
		int tmp = nums[left];
		nums[left] = nums[right];
		nums[right] = tmp;

		left++;
		right--;
	}
}
void rotate2(int* nums, int numsSize, int k)
{
	k = k % numsSize;
	 //前n-k个数据逆置
	my_reverse(nums, 0, numsSize - k - 1);
	//后k个数据逆置
	my_reverse(nums, numsSize - k, numsSize - 1);
	//整体逆置
	my_reverse(nums, 0, numsSize - 1);
}