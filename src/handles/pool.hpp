#ifndef VCS_US_OBJECT_POOL_HPP
#define VCS_US_OBJECT_POOL_HPP
struct ObjectPool {
    unsigned char* data;
    unsigned char* status;
    int count,first;
    template<class T> T* at(int i) const {
        if(i<0 || i>=count)return 0;
        if(status[i]&128)return 0;
        return reinterpret_cast<T*>(data)+i;
    }
};
typedef char validPool[sizeof(ObjectPool)==16 ? 1 : -1];
extern "C" {
extern ObjectPool *objectPool_08badef8,*objectPool_08badefc,*objectPool_08badf08;
}
#endif
