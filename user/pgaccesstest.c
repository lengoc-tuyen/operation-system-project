#include "kernel/types.h"
#include "kernel/riscv.h"
#include "user/user.h"

void
err(char *why)
{
  printf("pgaccesstest: FAIL: %s\n", why);
  exit(1);
}

void
pgaccess_test(void)
{
  unsigned int abits;

  printf("pgaccesstest: start\n");

  // Allocate 33 pages and align up so buf spans 32 full pages.
  char *raw = malloc(33 * PGSIZE);
  if(raw == 0)
    err("malloc failed");
  char *buf = (char *)PGROUNDUP((uint64)raw);

  // Clear any stale access bits before testing.
  if(pgaccess(buf, 32, &abits) < 0)
    err("pgaccess initial call failed");

  buf[PGSIZE * 1] += 1;
  buf[PGSIZE * 2] += 1;
  buf[PGSIZE * 30] += 1;

  unsigned int expected = (1U << 1) | (1U << 2) | (1U << 30);
  if(pgaccess(buf, 32, &abits) < 0)
    err("pgaccess second call failed");
  if(abits != expected){
    printf("expected 0x%x, got 0x%x\n", expected, abits);
    err("incorrect access bits set");
  }

  // Subsequent call without new accesses must return 0.
  if(pgaccess(buf, 32, &abits) < 0)
    err("pgaccess third call failed");
  if(abits != 0){
    printf("expected 0, got 0x%x\n", abits);
    err("access bits were not cleared");
  }

  // Invalid arguments should return -1.
  if(pgaccess(buf, -1, &abits) != -1)
    err("negative npages should fail");
  if(pgaccess(buf, 33, &abits) != -1)
    err("npages > 32 should fail");
  if(pgaccess(buf, 4, (void *)0xdeadbeefdeadbeefULL) != -1)
    err("invalid mask pointer should fail");

  free(raw);
  printf("pgaccesstest: OK\n");
}

int
main(int argc, char *argv[])
{
  pgaccess_test();
  exit(0);
}
