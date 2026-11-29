#include "jui/core_memory.h"

#include "jui/core.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

/// \reference https://www.gingerbill.org/article/2019/02/08/memory-allocation-strategies-002/#heading-2-5
/// \reference https://developer.ibm.com/articles/pa-dalign/
static uintptr_t align_forward(uintptr_t Pointer, const size_t Alignment)
{
  assert(is_power_of_two(Alignment));
  uintptr_t AlignedPointer = Pointer;
  // Same as `(AlignedPointer % A)` but faster since it's a power of two.
  uintptr_t Modulo = AlignedPointer & (Alignment-1);

  if (Modulo != 0)
  {
    // Push the address to the next aligned value.
    AlignedPointer += (Alignment - Modulo);
  }

  return AlignedPointer;
}

void arena_alloc(arena* Arena, const u64 Size)
{
  // TODO(jake): Likely the base functions for this arena could be abstracted at an OS-level (e.g., `mmap` or `VirtualAlloc`).
  Arena->Base = malloc(Size);
  Arena->Capacity = Size;
}

void arena_free(arena* Arena)
{
  free(Arena->Base);
  Arena->Base = NULL;
}

void* arena_push(arena* Arena, const u64 Size, const size_t Alignment)
{
  ASSERT(Arena->Offset + Size <= Arena->Capacity);

  // Retrieve the current position of the marker prior to incrementing it.
  // Adding to a void* is a GCC/clang extension. Cast this to a `char*` to indicate how many bytes to move ahead in memory.
  //
  //  ex: `(char*)Arena->Base + (Arena->Offset * 1)` //< To the compiler
  //      `(uint8)Arena->Base + (Arena->Offset * 8)` //< To the compiler
  uintptr_t UnalignedAddress = (uintptr_t)(((char*)Arena->Base) + Arena->Offset);
  uintptr_t AlignedAddress = align_forward(UnalignedAddress, Alignment);
  uintptr_t BaseAddress = (uintptr_t)Arena->Base;

  u64 AlignedOffset = (u64)(AlignedAddress - BaseAddress);
  u64 AllocatedSize = AlignedOffset + Size;
  ASSERT(AllocatedSize < Arena->Capacity);

  void* Memory = (void*)AlignedAddress;

  u64 Padding = AlignedOffset - Arena->Offset;
  Arena->Offset += Size + Padding;

  return Memory;
}

void* arena_push_zero(arena* Arena, u64 Size, const size_t Alignment)
{
  void* Memory = arena_push(Arena, Size, Alignment);
  memset(Memory, 0, Size);
  return Memory;
}

void arena_pop(arena* Arena, const u64 Size)
{
  Arena->Offset -= Size;
}

void arena_clear(arena* Arena)
{
  Arena->Offset = 0;
}
