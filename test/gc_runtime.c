/* The parity suite's moving-GC build also checks native growable buffers.
   A caught exception can produce the expected output while leaking storage
   that longjmp skipped. Track actual realloc/free pairs independently of
   the runtime's cleanup chain. Include the ABI before any system headers. */
#include "../rt/uhs.h"
#include <stdio.h>

typedef struct Buffer {
  void *ptr;
  const char *site;
  struct Buffer *next;
} Buffer;

static Buffer *buffers;

static Buffer **find_buffer(void *ptr) {
  Buffer **link = &buffers;
  while (*link && (*link)->ptr != ptr) link = &(*link)->next;
  return link;
}

static void *resize_buffer(void *ptr, size_t bytes, const char *site) {
  Buffer **link = find_buffer(ptr);
  void *next = realloc(ptr,bytes);
  if (!next) return NULL;
  if (!*link) {
    *link = malloc(sizeof **link);
    if (!*link) abort();
    (*link)->next = NULL;
  }
  (*link)->ptr = next;
  (*link)->site = site;
  return next;
}

static void release_buffer(void *ptr) {
  Buffer **link = find_buffer(ptr);
  if (*link) {
    Buffer *entry = *link;
    *link = entry->next;
    free(entry);
  }
  free(ptr);
}

#define realloc(p,n) resize_buffer(p,n,__func__)
#define free(p) release_buffer(p)
#define uhs_perform_io run_io
#include "../rt/rt.c"
#undef uhs_perform_io
#undef free
#undef realloc

/* Only the generated main calls this wrapper. A nested scheduler may
   legitimately return with scratch buffers belonging to its caller. */
W uhs_perform_io(UhsRT *rt, W action) {
  W result = run_io(rt,action);
  for (Buffer *b = buffers; b; b = b->next) {
    if (b->ptr == rt->pending.slots) continue; /* reusable arithmetic stack */
    fprintf(stderr,"unreleased native buffer from %s\n",b->site);
    exit(EXIT_FAILURE);
  }
  return result;
}
