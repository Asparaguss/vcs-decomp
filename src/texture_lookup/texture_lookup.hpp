#pragma once
#include "../texture_slots/pool.hpp"
namespace clean_radar {struct Texture;}
namespace clean_prepare {
using clean_texture::textureSlots;
typedef unsigned U;
using clean_texture::Byte;
using clean_radar::Texture;
struct Link {Link* next;Link* previous;};
struct TextureRef {U prefix[2]; Link entry; char name[32],mask[32]; U references;};
struct Dictionary {U prefix[2]; Link names; Link link;};
typedef char validLayout[sizeof(TextureRef)==84 && sizeof(Dictionary)==24 ? 1 : -1];
extern "C" {
extern U D_08bb06e8;
extern const char genericTexture[8];
extern Link dictionaries;
int findTextureSlot(const char*);
int compareMotionText(const char*,const char*);
U nameKey(const char*);
TextureRef* dictionaryByName(Dictionary*,const char*);
TextureRef* dictionaryByKey(Dictionary*,U);
TextureRef* findNamedTexture(const char*,const char*);
}
}
