// 0x0888fd6c - initializes the camera and projection global objects.
extern "C" void initCameraState_0888fd6c(void*);
extern "C" void initProjectionState_0888fd6c(void*);
extern "C" char g_cameraState_0888fd6c[64];
extern "C" char g_projectionState_0888fd6c;

extern "C" void f_888fd6c()
{
    initCameraState_0888fd6c(g_cameraState_0888fd6c);
    initProjectionState_0888fd6c(&g_projectionState_0888fd6c);
}
