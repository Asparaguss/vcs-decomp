typedef unsigned char Byte;
struct Position { float x, y, z; };
struct FrameMatrix { float m[16]; };
// A render frame: four bytes of object header, a parent link, an attached
// link, then two 4x4 matrices. The translation lives in matrix 0's position.
struct RenderFrame { Byte header[16]; FrameMatrix matrices[2]; };
struct FrameRow {
    signed char flags;
    Byte extra[3];
    Position translation;
    void* pose;
    int joint;
};
extern "C" void prepareRigidRow(FrameRow* row, unsigned context) {
    RenderFrame* f = (RenderFrame*)row->pose;
    FrameMatrix* m = &f->matrices[0];
    Position* p = (Position*)&m->m[12];
    row->flags = 0;
    row->translation = *p;
    row->joint = -1;
}
