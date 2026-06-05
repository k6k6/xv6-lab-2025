#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/riscv.h"

char data[9 * 4096];
int main(int argc, char* argv[]) {
  int a = 8;
  int* t = &a;
  int b = 8;
  int* t1 = &b;
  // Your code here.
  printf("%p\n", data);
  printf("%p\n", t);
  printf("%p\n", t1);
  char* p = data;
  printf("%p\n", sbrk(0));
  p = p - (unsigned long)p;
  printf("%d\n", (unsigned int)(unsigned long)p);
  for (;; p++) {
    if (((unsigned long)p >= 0xb000 && (unsigned long)p <= 0xbfff)
        // ||((unsigned long)p >= 0xd000 && (unsigned long)p <= 0xdfff)
    )
      continue;
    if (*p == 'j' && *(p + 1) == 'k') {
      // p += 16;
      p -= 16;
      printf("%s\n", p);
      p += 16;
      printf("%p\n", p);
      for (; *p != '\0'; p++) {
        // if (*p == '\0')
        // printf(" ");
        // else
        printf("%c", *p);
      }
      printf("\n");
      break;
    }
  }
  uint64 current_sz = (uint64)sbrk(0);

  // 计算页面数量
  uint64 page_count = PGROUNDUP(current_sz) / PGSIZE;

  printf("当前进程的用户数据段共使用了 %ld 个页面。\n", page_count);
  exit(1);
}
