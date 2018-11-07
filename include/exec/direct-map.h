// SPDX-License-Identifier: GPL-2.0

#ifndef QEMU_DIRECT_MAP_H
#define QEMU_DIRECT_MAP_H

#include <stdint.h>

#define QEMU_DIRECT_MAP_FLAGS_NONE  0x0
#define QEMU_DIRECT_MAP_FLAGS_READ  0x1
#define QEMU_DIRECT_MAP_FLAGS_WRITE 0x2
#define QEMU_DIRECT_MAP_FLAGS_EXEC  0x4

typedef struct QemuDirectMapOps {
    /**
     * hyp_map_func: Hypervisor specific map callback.  Same arguments
     * as qemu_direct_map, defined below.
     */
    int (*hyp_map_func)(uint64_t gpa, void *hva, uint64_t size,
                        uint32_t map_flags);

    /**
     * hyp_unmap_func: Hypervisor specific unmap callback.  Same arguments
     * as qemu_direct_unmap, defined below.
     */
    int (*hyp_unmap_func)(uint64_t gpa, uint64_t size);
} QemuDirectMapOps;

/**
 * qemu_direct_map_set_ops: set hypervisor specific ops.  Should only be called
 * once per VM instance.
 *
 * @ops: pointer to QemuDirectMapOps.  Must have a static lifetime.
 *
 * returns: zero on success, negative on failure.
 */
int qemu_direct_map_set_ops(QemuDirectMapOps *ops);

/**
 * qemu_direct_map: map memory into the guest.  Need to be used RAM direct map
 * memory regions.
 *
 * @gpa: guest physical address
 * @hva: host virtual address
 * @size: size of memory pointed to by hva
 * @flags: direct map flags
 *
 * returns: zero on success, negative on failure.
 */
int qemu_direct_map(uint64_t gpa, void *hva, uint64_t size, uint32_t map_flags);

/**
 * qemu_direct_unmap: Unmap memory from the guest.
 *
 * @gpa: guest physical address
 * @size: size of memory pointed to by hva
 *
 * Returns: Zero on success, negative on failure.
 */
int qemu_direct_unmap(uint64_t gpa, uint64_t size);

#endif  /* QEMU_DIRECT_MAP_H */
