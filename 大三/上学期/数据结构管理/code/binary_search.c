#include <stdio.h>
 int main(void)
 {
   int a[] = {3, 5, 8, 12, 14, 19, 27};
   int left = 0, right = 6;
   int x, pos = -1;
   printf("请输入要查找的整数：");
   if (scanf("%d", &x) != 1) {
      printf("输入有误。\n");
      return 1;
   }
   while (left <= right) {
      int mid = (left + right) / 2;
      if (a[mid] == x) {
         pos = mid;
         break;
      } else if (x < a[mid]) {
         right = mid - 1;
      } else {
         left = mid + 1;
      }
   }
   if (pos == -1) {
      printf("没有找到这个数。\n");
   } else {
      printf("找到了，在数组的第%d 个位置。\n", pos + 1);
   }
   return 0;
 }
