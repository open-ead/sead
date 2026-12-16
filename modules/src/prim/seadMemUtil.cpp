#include <basis/seadRawPrint.h>
#include <heap/seadHeapMgr.h>
#include <prim/seadMemUtil.h>
#include <prim/seadPtrUtil.h>

namespace sead
{
void* MemUtil::copyAlign32(void* dst, const void* src, size_t size)
{
    SEAD_ASSERT_MSG(size % 32 == 0, "size %% 32 == 0  size:%zu", size);
    SEAD_ASSERT_MSG(PtrUtil::isAligned(dst, 32) && PtrUtil::isAligned(src, 32),
                    "pointer must be 32-byte aligned. src:%p -> dst:%p", src, dst);
    return copy(dst, src, size);
}

// TODO: MemUtil::isStack (in platform specific .cpp)

bool MemUtil::isHeap(const void* addr)
{
    return HeapMgr::instance() && HeapMgr::isContainedInAnyHeap(addr);
}

s32 MemUtil::checkFillType(const void* ptr_, size_t size)
{
    const u8* ptr = static_cast<const u8*>(ptr_);
    if (ptr)
    {
        const u8 value = *ptr;
        if (size == 0)
            return value == 0 ? 1 : 0;

        size_t i = 1;
        while (true)
        {
            if (i >= size)
                return value == 0 ? 1 : 0;
            if (value != ptr[i++])
                break;
        }
    }
#ifdef MATCHING_HACK_NX_CLANG
    asm("");
#endif
    return 0;
}

// TODO: MemUtil::dumpMemoryBinary

}  // namespace sead
