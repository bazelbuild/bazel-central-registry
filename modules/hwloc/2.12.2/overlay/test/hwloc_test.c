#include <hwloc.h>
#include <stdio.h>

int main(void) {
    hwloc_topology_t topology;
    if (hwloc_topology_init(&topology) != 0) {
        fprintf(stderr, "hwloc_topology_init failed\n");
        return 1;
    }
    if (hwloc_topology_load(topology) != 0) {
        fprintf(stderr, "hwloc_topology_load failed\n");
        hwloc_topology_destroy(topology);
        return 1;
    }
    int depth = hwloc_topology_get_depth(topology);
    int npus = hwloc_get_nbobjs_by_type(topology, HWLOC_OBJ_PU);
    printf("hwloc %s: depth=%d, PUs=%d\n", HWLOC_VERSION, depth, npus);
    hwloc_topology_destroy(topology);
    return (depth > 0 && npus > 0) ? 0 : 1;
}
