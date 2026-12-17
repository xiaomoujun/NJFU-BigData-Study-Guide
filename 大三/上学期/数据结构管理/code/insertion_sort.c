#include <stdio.h>
int main(void)
{
  int a[] = {9, 2, 7, 4, 1, 6};
  int n = 6;
  printf("排序前：");
  for (int i = 0; i < n; i++) {
     printf("%d ", a[i]);
  }
  for (int i = 1; i < n; i++) {
     int key = a[i];
     int j = i - 1;
     while (j >= 0 && a[j] > key) {
       a[j + 1] = a[j];
       j--;
     }
     a[j + 1] = key;
  }
  printf("\n 排序后：");
  for (int i = 0; i < n; i++) {
     printf("%d ", a[i]);
  }
  printf("\n");
  return 0;
}
