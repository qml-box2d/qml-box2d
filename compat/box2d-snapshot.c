// SPDX-License-Identifier: Zlib

#include <string.h>

// Box2D 3.2.0 restores empty arrays with memset(NULL, 0, 0), which is
// undefined in C17. Keep this workaround local to the snapshot source.
static inline void *clearSnapshotBytes(void *dest, int value, size_t count)
{
    return count ? memset(dest, value, count) : dest;
}

#define memset clearSnapshotBytes
#include "../external/box2d/src/snapshot.c"
#undef memset
