// SPDX-License-Identifier: GPL-2.0

#include "qemu/osdep.h"
#include "exec/direct-map.h"
#include "exec/memory.h"
#include "exec/address-spaces.h"

#define MAX_SLOTS 4096

struct MemoryRegionInfo {
    int used;
    MemoryRegion mr;
    uint64_t gpa;
};

static struct MemoryRegionInfo memory_regions[MAX_SLOTS];

static int tcg_direct_map(uint64_t gpa, void *hva, uint64_t size,
                          uint32_t flags)
{
    MemoryRegion *system_memory = get_system_memory();
    for (uint32_t slot = 0; slot < MAX_SLOTS; slot++) {
        if (memory_regions[slot].used) {
            continue;
        }

        MemoryRegion *mr = &(memory_regions[slot].mr);
        memory_region_init_ram_ptr(mr, NULL, "tcg-direct-mapped", size, hva);
        memory_region_add_subregion(system_memory, gpa, mr);
        memory_regions[slot].gpa = gpa;
        memory_regions[slot].used = 1;
        return 0;
    }

    return -EINVAL;
}

static int tcg_direct_unmap(uint64_t gpa, uint64_t size)
{
    MemoryRegion *system_memory = get_system_memory();
    for (uint32_t slot = 0; slot < MAX_SLOTS; slot++) {
        if (memory_regions[slot].gpa != gpa) {
            continue;
        }

        MemoryRegion *mr = &(memory_regions[slot].mr);
        memory_region_del_subregion(system_memory, mr);

        memory_regions[slot].gpa = 0;
        memory_regions[slot].used = 0;
        return 0;
    }

    return -EINVAL;
}

struct QemuDirectMapOps default_map_ops = {
    .hyp_map_func = tcg_direct_map,
    .hyp_unmap_func = tcg_direct_unmap,
};

struct QemuDirectMapOps *map_ops = &default_map_ops;

int qemu_direct_map_set_ops(QemuDirectMapOps *ops)
{
    map_ops = ops;
    return 0;
}

int qemu_direct_map(uint64_t gpa, void *hva, uint64_t size, uint32_t map_flags)
{
    return map_ops->hyp_map_func(gpa, hva, size, map_flags);
}

int qemu_direct_unmap(uint64_t gpa, uint64_t size)
{
    return map_ops->hyp_unmap_func(gpa, size);
}
