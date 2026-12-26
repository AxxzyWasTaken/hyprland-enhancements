#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <xf86drm.h>
#include <xf86drmMode.h>

int main(void) {
    const char *cards[] = {"/dev/dri/card0", "/dev/dri/card1", "/dev/dri/card2", NULL};
    for (int i = 0; cards[i]; i++) {
        int fd = open(cards[i], O_RDONLY | O_CLOEXEC);
        if (fd < 0) continue;
        drmVersionPtr ver = drmGetVersion(fd);
        drmModeResPtr res = drmModeGetResources(fd);
        printf("%s: driver=%s\n", cards[i], ver ? ver->name : "?");
        if (res) {
            printf("  fb width: %u..%u, height: %u..%u, crtcs=%d, connectors=%d\n",
                   res->min_width, res->max_width, res->min_height, res->max_height,
                   res->count_crtcs, res->count_connectors);
            drmModeFreeResources(res);
        }
        uint64_t val = 0;
        if (drmGetCap(fd, DRM_CAP_CURSOR_WIDTH, &val) == 0) printf("  cursor_w=%llu", (unsigned long long)val);
        if (drmGetCap(fd, DRM_CAP_CURSOR_HEIGHT, &val) == 0) printf(" cursor_h=%llu\n", (unsigned long long)val);
        if (ver) drmFreeVersion(ver);
        close(fd);
    }
    return 0;
}
