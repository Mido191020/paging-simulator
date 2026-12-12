#define PAGING_NO_MAIN
#include "../main.cpp"
#include <cassert>
#include <cstdio>

static void test_translation_and_tlb_hit_miss(void) {
    System_Boot();
    TLB_Hits = 0;
    TLB_Misses = 0;

    /* First access to 0x1042 -> TLB miss + IPT page fault, allocates frame */
    u64 pa1 = Translate_With_TLB(1, 0x1042);
    assert(pa1 != ERR_PAGE_FAULT);
    assert(get_offset(pa1) == 0x042);
    assert(TLB_Misses == 1 && TLB_Hits == 0);

    /* Second access to same page -> TLB hit */
    u64 pa2 = Translate_With_TLB(1, 0x1099);
    assert(pa2 != ERR_PAGE_FAULT);
    assert(get_VPN(pa2) == get_VPN(pa1));
    assert(get_offset(pa2) == 0x099);
    assert(TLB_Hits == 1);

    /* Store and Load round-trip */
    Store(1, 0x1042, 'Z');
    assert(Load(1, 0x1042) == 'Z');

    System_Shutdown();
}

static void test_oom_returns_err_page_fault(void) {
    /* Re-initialize fresh IPT/TLB */
    System_IPT = new HashTable;
    System_TLB = new TLB_table;
    System_Boot();

    for (u64 i = 0; i < TOTAL_FRAMES; ++i) {
        u64 pa = Translate_With_TLB(2, (i + 1) << 12);
        assert(pa != ERR_PAGE_FAULT);
    }
    /* 33rd unique page must fail cleanly with ERR_PAGE_FAULT */
    u64 oom = Translate_With_TLB(2, (TOTAL_FRAMES + 1) << 12);
    assert(oom == ERR_PAGE_FAULT);

    System_Shutdown();
}

int main() {
    test_translation_and_tlb_hit_miss();
    test_oom_returns_err_page_fault();
    std::printf("All paging-simulator unit tests passed.\n");
    return 0;
}
