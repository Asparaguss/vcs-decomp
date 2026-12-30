#include "../memory/allocator.hpp"
namespace clean_cycle_action { struct Pad; }
namespace clean_framed_selection {
using clean_heap::Byte;
using clean_heap::U;
using clean_cycle_action::Pad;
struct Buttons {
    Byte prefix[10];
    short back;
    Byte gap[2];
    short forward;
    Byte rest[34];
};
struct Input {
    Buttons current,previous;
    bool forwardPressed()const{
        return current.forward && !previous.forward;
    }
    bool backPressed()const{
        return current.back && !previous.back;
    }
};
struct Entry {
    U first;
    float x,y,z;
    Byte tag,tail[3];
};
extern "C" {
Pad* controllerForPlayer(int);
U allocationMessage(const char*);
void abortRuntime();
extern char framedVectorError[7];
}
struct Store {
    Entry *first,*end,*limit;
    U size()const{return end-first;}
    Entry& at(U index)const{
        if(index>=size()){
            allocationMessage(framedVectorError);
            abortRuntime();
        }
        return first[index];
    }
};
struct Menu {
    Byte before[204];
    Store rows;
    U selected;
    Byte after[24];
    Byte changed;
};
typedef char validLayout[sizeof(Buttons)==50 && sizeof(Entry)==20 && sizeof(Store)==12 && sizeof(Menu)==248 ? 1 : -1];

extern "C" void moveFramedSelection(Menu* menu)
{
    if(menu->rows.size()<2)return;
    bool forward=reinterpret_cast<Input*>(controllerForPlayer(0))->forwardPressed();
    bool back=reinterpret_cast<Input*>(controllerForPlayer(0))->backPressed();
    for(U i=0;i<menu->rows.size();++i){
        if(i==menu->selected){
            U first=menu->rows.at(i).first;
            if(forward && i!=menu->rows.size()-1){
                menu->rows.at(i).first=menu->rows.at(i+1).first;
                menu->rows.at(i+1).first=first;
                Byte tag=menu->rows.at(i).tag;
                menu->rows.at(i).tag=menu->rows.at(i+1).tag;
                menu->rows.at(i+1).tag=tag;
                float z=menu->rows.at(i).z;
                menu->rows.at(i).z=menu->rows.at(i+1).z;
                menu->rows.at(i+1).z=z;
                ++menu->selected;
                menu->changed=1;
                return;
            }else if(back && i!=0){
                menu->rows.at(i).first=menu->rows.at(i-1).first;
                menu->rows.at(i-1).first=first;
                Byte tag=menu->rows.at(i).tag;
                menu->rows.at(i).tag=menu->rows.at(i-1).tag;
                menu->rows.at(i-1).tag=tag;
                float z=menu->rows.at(i).z;
                menu->rows.at(i).z=menu->rows.at(i-1).z;
                menu->rows.at(i-1).z=z;
                --menu->selected;
                menu->changed=1;
                return;
            }
        }
    }
}
}
