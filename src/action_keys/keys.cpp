namespace clean_actions {
typedef unsigned char Byte;
struct ActionKey {
    Byte prefix[16];
    unsigned short clip;
    Byte group,id;
    float start,scale;
    Byte flags,tail[3];
};
struct ActionKeys { ActionKey* keys; int count; };
typedef char validKeySize[sizeof(ActionKey)==32 ? 1 : -1];
extern "C" {
// 0881dd84
Byte actionByte(ActionKeys* a,Byte group,unsigned short clip)
{
    for(int i=0;i<a->count;++i)
        if(group==a->keys[i].group && clip==a->keys[i].clip)return a->keys[i].id;
    return 0;
}

// 0881dde8
ActionKey* findActionKey(ActionKeys* a,Byte group,unsigned short clip)
{
    for(int i=0;i<a->count;++i)
        if(group==a->keys[i].group && clip==a->keys[i].clip)return &a->keys[i];
    return 0;
}

// 0881de58
Byte actionFlags(ActionKeys* a,Byte group,unsigned short clip)
{
    for(int i=0;i<a->count;++i)
        if(group==a->keys[i].group && clip==a->keys[i].clip)return a->keys[i].flags;
    return 0;
}

// 0881debc
float actionStart(ActionKeys* a,Byte group,unsigned short clip)
{
    for(int i=0;i<a->count;++i)
        if(group==a->keys[i].group && clip==a->keys[i].clip)return a->keys[i].start;
    return 0.f;
}

// 0881df20
float actionScale(ActionKeys* a,Byte group,unsigned short clip)
{
    for(int i=0;i<a->count;++i)
        if(group==a->keys[i].group && clip==a->keys[i].clip)return a->keys[i].scale;
    return 0.3f;
}
}
}
