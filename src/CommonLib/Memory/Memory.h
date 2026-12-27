/* Memory.h */

#ifndef _MEMORY_H_
#define _MEMORY_H_

#include "Types.h"

#if defined(_WIN64)
#include <stdint.h>
#define MEMORY_UNINIT_PATTERN ((uintptr_t)0xCDCDCDCDCDCDCDCDULL)
#elif defined(_WIN32)
#include <stdint.h>
#define MEMORY_UNINIT_PATTERN ((uintptr_t)0xCDCDCDCDUL)
#endif

#if defined(_WIN64) || defined(_WIN32)
INLINE int Memory_isValid(const void * p)
{
  uintptr_t addr = (uintptr_t)p;
  return (addr != 0) && (addr != MEMORY_UNINIT_PATTERN);
}
#define MEMORY_IS_VALID(p) (Memory_isValid(p))
#define MEMORY_IS_INVALID(p) (!MEMORY_IS_VALID(p))
#else
#define MEMORY_IS_VALID(p) ((p) != 0)
#define MEMORY_IS_INVALID(p) (!MEMORY_IS_VALID(p))
#endif

PUBLIC void* Memory_alloc(unsigned int nbBytes);
PUBLIC void * Memory_realloc(void * pointer, unsigned int prevSizeBytes, unsigned int newSizeBytes);
PUBLIC void Memory_free(void* pointer, unsigned int nbBytes);
PUBLIC void Memory_set(void * pointer, unsigned char val, unsigned int nbBytes);
PUBLIC void Memory_copy(void * pointer, void * src, unsigned int nbBytes);
PUBLIC int Memory_ncmp(void * pointer, void * compared, unsigned int nbBytes);
PUBLIC int Memory_cmp(void * pointer, const void * compared);
PUBLIC unsigned int Memory_len(const void * pointer);
PUBLIC void Memory_report();
PUBLIC int Memory_getAllocRequestNb();
PUBLIC int Memory_getFreeRequestNb();

#endif /* _MEMORY_H_ */
