#include <dlfcn.h>
#include <stdio.h>

int main(void) {
  void *handler = dlopen("./libm.so", RTLD_LAZY);
  if (handler == NULL) {
    perror("can't find handler");
    return -1;
  }

  int (*add)(int, int);
  add = (int (*)(int, int))dlsym(handler, "add");
  if (add == NULL) {
    perror("add");
    return -1;
  }

  printf("2 + 2 = %d", add(2, 2));
  dlclose(handler);
}
