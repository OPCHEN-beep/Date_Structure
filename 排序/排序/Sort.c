#include "Sort.h"

void PrintArray(int* a, int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d ", a[i]);
    }
    printf("\n");
}

void Swap(int* p1, int* p2)
{
    int tmp = *p1;
    *p1 = *p2;
    *p2 = tmp;
}


//插入排序
//时间复杂度：O(n^2)
void InsertSort(int* a, int n)
{
	for (int i = 0; i < n - 1; i++)
	{
		int end = n;
		int tmp = a[end + 1];
		//[0,end]有序，end+1位置的值插入[0,end],保持有序
		while (end >= 0)
		{
			if (tmp < a[end])
			{
				a[end + 1] = a[end];
				--end;
			}
			else
			{
				break;
			}
		}
		a[end + 1] = tmp;
	}
}


//冒泡排序
void BubbleSort(int* a, int n)
{
	for (int i = 0; i < n - 1; i++)
	{
		int flag = 0;
		for (int j = 0; j < n - 1 - i; j++)
		{
			if (a[j] > a[j + 1])
			{
				Swap(&a[j], &a[j + 1]);
			}
		}

		if (flag == 0)
		{
			break;
		}
	}
}


//希尔排序
//1.预排序，让数组接近有序
//	(gap越大，大的可以越快跳到后面，小的数可以越快跳到前面，越不接近有序；
//   gap越小，跳的越慢，但是越接近有序。当gap==1时，相当于插入排序就有序了)
//2.插入排序
//时间复杂度：O(n^1.3)
void ShellSort(int* a, int n)
{
	int gap = n;
	while (gap>1)
	{
		// +1是保证最后一个gap一定是1
		// gap > 1时是预排序
		// gap == 1时是插入排序
		gap = gap / 3 + 1;

		for (int j = 0; j < gap; j++)
		{
			for (size_t i = 0; i < n - gap; i += gap)
			{
				int end = 0;
				int tmp = a[end + gap];
				while (end >= 0)
				{
					if (tmp < a[end])
					{
						a[end + gap] = a[end];
						end -= gap;
					}
					else
					{
						break;
					}
				}
				a[end + gap] = tmp;
			}
			printf("gap = %2d->\n", gap);
            PrintArray(a, n);
		}
	}
}


//选择排序
void SelectSort(int* a, int n)
{
	int begin = 0, end = n - 1;
	int mini = begin, maxi = begin;
	for (int i = begin + 1; i <= end; ++i)
	{
		if (a[i] > a[maxi])
		{
			maxi = i;
		}

		if (a[i] < a[mini])
		{
			mini = i;
		}
	}

	Swap(&a[begin], &a[mini]);
	if (begin == maxi)
		maxi = mini;

    Swap(&a[end], &a[maxi]);
	++begin;
	--end;
}


//快速排序
//避免有序情况下，效率退化
//1.随机选key
//2.三数取中
int GetMid(int* a, int left, int right)
{
	int midi = (left + right) / 2;
	if (a[left] < a[midi])
	{
		if (a[midi] < a[right])
		{
            return midi;
		}
		else if (a[left] < a[right])
		{
			return right;
		}
		else
		{
			return left;
		}
	}
	else
	{
		if (a[midi] > a[right])
		{
			return midi;
		}
		else if (a[left] < a[right])
		{
			return left;
		}
		else
		{
			return right;
		}
	}
}

void QuickSort(int* a, int left,int right)
{
	if (left >= right)
		return;

	//小区间优化，不再递归分割排序，减少递归的次数
	if ((right - left + 1) < 10)
	{
		InsertSort(a + left, right - left + 1);
	}

	else
	{
		//三数取中
		int midi = GetMid(a, left, right);
		Swap(&a[left], &a[midi]);

		int keyi = left;
		int begin = left, end = right;
		while (begin < end)
		{
			//右边找小
			while (begin < end && a[end] >= a[keyi])
			{
				--end;
			}

			//左边找大
			while (begin < end && a[begin] <= a[keyi])
			{
				++begin;
			}

			Swap(&a[begin], &a[end]);
		}

		Swap(&a[keyi], &a[begin]);
		keyi = begin;

		QuickSort(a, left, keyi - 1);
		QuickSort(a, keyi + 1, right);
	}
}