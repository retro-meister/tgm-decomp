#include "game.h"
s16 g_camera_height;
s16 g_camera_angle;
s16 g_camera_fov;
s16 g_camera_dist;

void View_SetProjection(s32 fov, s32 dist);
void View_LookAt(s32 x0, s32 y0, s32 z0, s32 x1, s32 y1, s32 z1, s32 roll);

void Camera_Apply(void);

void Camera_Init(void) {
    g_camera_fov = 400;
    g_camera_angle = 0;
    g_camera_dist = 570;
    g_camera_height = 154;
    Camera_Apply();
}

void Camera_Apply(void) {
    s32 x;
    s32 z;

    View_SetProjection(g_camera_fov, 10);
    x = g_camera_dist * rsin(g_camera_angle) / 4096;
    z = g_camera_dist * rcos(g_camera_angle) / 4096;
    View_LookAt(x, g_camera_height, z, 0, 0x9A, 0, 0);
}
