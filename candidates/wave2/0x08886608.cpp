typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
struct Vec3 { float x, y, z; };
struct Vec4 { float x, y, z, w; };
extern "C" {
extern int scriptParameters_08bc7408[32];
extern void* service_08bb343c;
void collectParameters_0886589c(ScriptThread*, U*, int, int*);
void create_08b65844();
void addPoint_0880da6c(void*, int, Vec3*);
int fn_08886608(ScriptThread* t) {
    collectParameters_0886589c(t, &t->cursor, 4, scriptParameters_08bc7408);
    float* p = reinterpret_cast<float*>(scriptParameters_08bc7408);
    float x = p[1];
    float y = p[2];
    float z = p[3];
    if (!service_08bb343c) create_08b65844();
    void* svc = service_08bb343c;
    int id = scriptParameters_08bc7408[0];
    Vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    addPoint_0880da6c(svc, id, reinterpret_cast<Vec3*>(&v));
    return 0;
}
}
