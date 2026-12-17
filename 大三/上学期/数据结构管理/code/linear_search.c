#include <stdio.h>
int main(void)
{
  int a[] = {12, 5, 19, 8, 27, 3, 14};
  int n = 7;
  int x, pos = -1;
  printf("请输入要查找的整数：");
  if (scanf("%d", &x) != 1) {
     printf("输入有误。\n");
     return 1;
  }
  for (int i = 0; i < n; i++) {
     if (a[i] == x) {
        pos = i;
        break;
     }
  }
  if (pos == -1) {
     printf("没有找到这个数。\n");
  } else {
     printf("找到了，在数组的第%d 个位置。\n", pos + 1);
  }
  return 0;
}
