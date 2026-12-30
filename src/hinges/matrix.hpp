#ifndef VCS_HINGE_MATRIX_HPP
#define VCS_HINGE_MATRIX_HPP
namespace clean_vehicle {
typedef int Quad __attribute__((mode(V4SF)));
struct V4 { float x,y,z,w; };
union Vector { V4 v; Quad q; };
struct Matrix;
extern "C" {
    void releaseMatrix(void*);
    void updateMatrix(Matrix*);
    void setRotation(Matrix*,float,float,float);
    void setTranslation(Matrix*,float,float,float);
    void applyMatrix(Matrix*);
}

struct Matrix {
    Vector rows[4];
    void* attachment;
    unsigned reserved;
    unsigned owns:1,rest:31;
    Matrix():attachment(0) {}
    void attach(void* target) {
        if(attachment && (owns))releaseMatrix(attachment);
        attachment=target;
        owns=0;
        updateMatrix(this);
    }
    ~Matrix() {
        if((owns) && attachment)releaseMatrix(attachment);
    }
};

}
#endif
