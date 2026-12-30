#include "../menu_actions/widget.hpp"
namespace clean_textured_controls {
using clean_radar::Texture;
using clean_radar::Byte;
using clean_radar_icons::Sprite;
struct Hud {Byte toIcons[0x2aac];Sprite icons[72];};
struct Name {const char* texture;const char* mask;};
using clean_menu_actions::Widget;
using clean_menu_actions::Text;
struct Board : Widget {Texture* images[9];Text names[9];Text slot;};
struct PanelEntry {Byte pad[20];Texture* texture;Text name;};
struct Panel : Widget {
    Text slot,name;
    Texture* image;
    PanelEntry *first,*last,*limit;
    Byte toFooter[0xf4-0xe0];
    Texture* footer;
    Text footerName;
};
typedef char validLayout[sizeof(Board)==0x154 && sizeof(PanelEntry)==36 && sizeof(Panel)==0x104 ? 1:-1];
extern "C" {
void saveDictionary();
int findTextureSlot(const char*);
void selectSlot(int);
Texture* acquireSpriteTexture(const char*,const char*);
void restoreDictionary();
void loadMaskedSprite(Sprite*,const char*,const char*);
void resetHudAfterLoad(Hud*);
extern const Name hudNames[72];
extern const char hudSlot[4];
extern Texture* hud_sniper;
extern Texture* hud_rocket;
extern Texture* hud_laser;
extern Texture* hud_dot;
extern Texture* hud_finder;
extern const char name_sniper[11];
extern const char name_rocket[11];
extern const char name_laser[10];
extern const char name_dot[9];
extern const char mask_dot[10];
extern const char name_finder[15];
extern const char mask_finder[16];
// The two direct callers supply an unused second word. The service owns all sprites.

void loadHudTextures(Hud* self,unsigned)
{
    int slot=findTextureSlot(hudSlot);
    saveDictionary();
    selectSlot(slot);
    for(int i=0;i<72;++i)loadMaskedSprite(&self->icons[i],hudNames[i].texture,hudNames[i].mask);
    if(!hud_sniper)hud_sniper=acquireSpriteTexture(name_sniper,0);
    if(!hud_rocket)hud_rocket=acquireSpriteTexture(name_rocket,0);
    if(!hud_laser)hud_laser=acquireSpriteTexture(name_laser,0);
    if(!hud_dot)hud_dot=acquireSpriteTexture(name_dot,mask_dot);
    if(!hud_finder)hud_finder=acquireSpriteTexture(name_finder,mask_finder);
    restoreDictionary();
    resetHudAfterLoad(self);
}

void loadBoardTextures(Board* self)
{
    saveDictionary();
    selectSlot(findTextureSlot(self->slot.first));
    for(int i=0;i<9;++i){
        const Text& texture=self->names[i];
        const char* name=texture.first;
        self->images[i]=acquireSpriteTexture(name,name);
    }
    restoreDictionary();
}

void loadPanelTextures(Panel* self)
{
    saveDictionary();
    selectSlot(findTextureSlot(self->slot.first));
    self->image=acquireSpriteTexture(self->name.first,self->name.first);
    // Use PSP user addresses for the count, including two null endpoints on an empty panel.
    for(unsigned i=0;i<unsigned((reinterpret_cast<int>(self->last)-
            reinterpret_cast<int>(self->first))/int(sizeof(PanelEntry)));++i){
        const Text& texture=self->first[i].name;
        const char* name=texture.first;
        self->first[i].texture=acquireSpriteTexture(name,name);
    }
    self->footer=acquireSpriteTexture(self->footerName.first,self->footerName.first);
    restoreDictionary();
}
}
}
