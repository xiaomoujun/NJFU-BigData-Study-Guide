#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_N 100

void quickSort(int a[], int left, int right)
{
  if (left >= right) {
     return;
  }
  int key = a[right];
  int i = left;
  for (int j = left; j < right; j++) {
     if (a[j] <= key) {
        int temp = a[i];
        a[i] = a[j];
        a[j] = temp;
        i++;
     }
  }
  int temp = a[i];
  a[i] = a[right];
  a[right] = temp;
  quickSort(a, left, i - 1);
  quickSort(a, i + 1, right);
}

int main(void)
{
  int a[MAX_N];
  int n;
  printf("请输入需要排序的整数个数（1~100）：");
  if (scanf("%d", &n) != 1 || n < 1 || n > MAX_N) {
     printf("输入有误，请输入 1~100 之间的整数。\n");
     return 1;
  }
  srand((unsigned int)time(NULL));
  for (int i = 0; i < n; i++) {
     a[i] = rand() % 100;
  }
  printf("排序前：");
  for (int i = 0; i < n; i++) {
     printf("%d ", a[i]);
  }
  quickSort(a, 0, n - 1);
  printf("\n 排序后：");
  for (int i = 0; i < n; i++) {
     printf("%d ", a[i]);
  }
  printf("\n");
  return 0;
}
