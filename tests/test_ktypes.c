/* SPDX-License-Identifier: MIT */
#include "ktypes.h"

STATIC_ASSERT(sizeof(uint8_t) == 1, "uint8_t width");
STATIC_ASSERT(sizeof(uint16_t) == 2, "uint16_t width");
STATIC_ASSERT(sizeof(uint32_t) == 4, "uint32_t width");
STATIC_ASSERT(sizeof(uint64_t) == 8, "uint64_t width");
STATIC_ASSERT(sizeof(int8_t) == 1, "int8_t width");
STATIC_ASSERT(sizeof(int16_t) == 2, "int16_t width");
STATIC_ASSERT(sizeof(int32_t) == 4, "int32_t width");
STATIC_ASSERT(sizeof(int64_t) == 8, "int64_t width");
STATIC_ASSERT(sizeof(size_t) == sizeof(void *), "size_t is pointer-sized");
STATIC_ASSERT(sizeof(intptr_t) == sizeof(void *), "intptr_t is pointer-sized");
STATIC_ASSERT(sizeof(uintptr_t) == sizeof(void *), "uintptr_t is pointer-sized");
STATIC_ASSERT(sizeof(ptrdiff_t) == sizeof(void *), "ptrdiff_t is pointer-sized");
STATIC_ASSERT(sizeof(vaddr_t) == sizeof(void *), "vaddr_t is pointer-sized");
STATIC_ASSERT(sizeof(paddr_t) == 8, "paddr_t is 64-bit");
STATIC_ASSERT((uint64_t)0 - 1U == UINT64_MAX, "UINT64_MAX");
STATIC_ASSERT((size_t)0 - 1U == SIZE_MAX, "SIZE_MAX");
STATIC_ASSERT((uintptr_t)0 - 1U == UINTPTR_MAX, "UINTPTR_MAX");
STATIC_ASSERT((int8_t)-1 < 0 && UINT8_MAX == 255U, "integer signedness");
STATIC_ASSERT(UINT32_MAX == 4294967295U, "UINT32_MAX");
STATIC_ASSERT(INT32_MIN < 0 && INT32_MAX > 0, "INT32 limits");

struct pair {
    int first;
    int second;
};

int main(void)
{
    int values[4];
    struct pair pair = { 1, 2 };
    int *second = &pair.second;
    struct pair *recovered = container_of(second, struct pair, second);
    bool ok = true;

    if (ARRAY_SIZE(values) != 4U)
        return 1;
    if (MIN(7, 3) != 3 || MAX(7, 3) != 7 || CLAMP(9, 0, 5) != 5)
        return 2;
    if (BIT(3) != 8UL || BIT64(4) != 16ULL)
        return 3;
    if (ALIGN_UP(5U, 4U) != 8U || ALIGN_DOWN(7U, 4U) != 4U)
        return 4;
    if (!IS_ALIGNED(16U, 8U) || IS_ALIGNED(17U, 8U))
        return 5;
    if (recovered != &pair || recovered->first != 1)
        return 6;
    if (NULL != (void *)0 || !ok || false)
        return 7;
    if (SSIZE_MAX <= 0 || PTRDIFF_MAX <= 0 || INTPTR_MAX <= 0)
        return 8;
    if (INTMAX_MIN >= 0 || UINTMAX_MAX == 0U)
        return 9;
    return 0;
}
