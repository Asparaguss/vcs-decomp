// 0x08a28d34: per-frame camera mode selection (the counterpart of CamControl in the related games).
// Build flags and open questions are in manifest.json.
#include "camera_control.hpp"
extern "C" {
extern Byte D_08baff9c;
extern Byte currentPlayerIndex;
extern PlayerInfo playerTable[];
extern Byte D_08bb3e08,D_08bb3b81;
extern short requestedMode_08bb3918;
int playerZoneBit1();
int playerZoneBit2();
Zone* currentInteriorZone();
Pad* controllerForPlayer(int);
int delegate_0898d354(Pad*);
Entity* playerState();
void restore_08a1ca0c(Camera*);
void resetCamera(Camera*);
int isModel173_08a1a8a8(int);
int test_0896d754(const Vec*);
int readByte_0896d890();
int lineClear_088967ac(const Vec&,const Vec&,bool,bool,bool,bool,bool,bool,bool,bool);
float groundZ_08893460(float,float,float,bool*);
float tan_08a1ab4c(float);
Vec* construct_08a1ac10(Vec*,float,float,float);
void positionActionView(Camera*,const Vec*,const Vec*);
int leaf_08b01e00(Entity*);
int viewIndex(Camera*,int,int*);
extern float lowViewRange[],middleViewRange[],highViewRange[];
struct ColModel;
int readShort_08a1adb8(Entity*);
ColModel* colModel_08a1ad3c(int);
Vec* member_08a1ad5c(ColModel*);
Vec* member_08a1ad54(ColModel*);
int playerZoneBit4();
int cameraZoneBit8();
int playerZoneBit8();
float readFloat_08a1a71c();
float lesser_08a1a6a0(const float&,const float&);
float greaterValue_08a1a6c8(const float&,const float&);
void wellBuffer_08a1a730(float,float*,float*,float,float,bool);
int inWater_0899b1a8(Cam*);
int entityKind_08a1ada4(Entity*);
int entityKind_08a1ad90(Entity*);
Vec* member_08a1acdc(Entity*);
int* member_08a1ca04(Entity*);
extern U D_08bb194c;
Vec* copy_08a1ac44(Vec*,const Vec*);
int greaterInt_08a1a8c8(const int&,const int&);
int leaf_089990e0(Cam*);
int hasF81c_08a1e95c(Entity*);
Entity* readWord_08a1e968(Entity*);
extern float D_08bb0118;
extern Byte D_08bb0114;
float sqrt_08a1abcc(float);
float angle_08a1adec(float,float);
float cos_08a1ab28(float);
float sin_08a1aaa8(float);
struct ColPoint {Byte data[0x20];};
int processLine_0889786c(const Vec&,const Vec&,ColPoint*,Entity**,bool,bool,bool,bool,bool,bool,bool,bool,bool);
float* identity_08a1ade4(ColPoint*);
Vec* copy3_08a1ac24(Vec*,const float*);
extern Byte D_08bb0115;
extern int lastState_08bb391c;
extern int savedMode_08bb3920;
Entity* readWord_08a1e970(Entity*);
int readWord_08a1ae64(Entity*);
extern Byte D_08baffc4;
void alignPedView(Camera*);
int differentCoordinates(const Vec*,const Vec*);
void registerReference(Entity*,Entity**);
extern Byte D_08bb2dd5;
void cinema_08a1df50(Camera*);
void cinema_08a1e15c(Camera*);
void cinema_08a1e2d0(Camera*);
void cinema_08a1e030(Camera*);
void clearByte_08a1e3fc(Camera*);
float angle_08a1ab74(float,float);
float heading_08a1ace4(Entity*);
float abs_08a1a724(float);
extern float D_08baff68;
extern Byte escapeStreamLock;
int test_08906704(Entity*);
void writeFloat_08a1e980(Entity*,float);
void writeFloat_08a1e988(Entity*,float);
void startTransition_08a2dfe0(Camera*,short);
int test_0898d560(Pad*);
void enableCamera_08a1ad7c(Pad*);
void detachCamera(Camera*);
int forward_0898d3f4(Pad*);
struct Service{int handle;};     // small enough to be addressed through gp
extern Service service_08bb3bb8;
void notifyLabelChanged(Service*,int,int);
}
Vec add(const Vec&,const Vec&);          // 0x08a1a638
Vec sub(const Vec&,const Vec&);          // 0x08a1a650
Vec scale(float,const Vec&);             // 0x08a1a668
Vec scaleBy(const Vec&,float);           // 0x08a1a684
#define MODE requestedMode_08bb3918
// Stands for a statement that compiles to nothing (a release-build assert or debug print).
// Where the original keeps an assignment in its own block and leaves the following branch's
// delay slot empty, a statement of this kind after the assignment reproduces it.
#define COMPILED_OUT() do{}while(0)
// Three-way mode choices whose arms the original keeps as separate stores are written through
// these small inline setters: with plain assignments in every arm the compiler folds the arms
// into one conditional value and a single store.
inline void requestMode(int m){requestedMode_08bb3918=m;}
#define CAM cams[activeCam]

void Camera::control_08a28d34()
{
    bool flagS6=false;
    bool flagFp=false;
    bool inStairs=false;
    float zoomSwitchDistance=13.0f;
    int previousMode=cams[activeCam].mode;
    Vec centre,doorPos1,doorPos2,targetPos,centreToDoor,camPos;
    // Scratch locals declared once and reused by several blocks. The original keeps each of them in the
    // same register in every block that uses it, which the compiler only does for one shared variable:
    // found, whichDoor: both garage/stairs blocks; ground: both; distance: the two unused door distances and
    // the weapon block's distance; margin: camera height (ped block) and weapon range; floor: floor height
    // (vehicle block) and the weapon block's angle. The names also set operand order (alphabetical).
    bool found;
    int whichDoor;
    float distance;
    float margin;
    float ground;
    float floor;
    f7ad=0;
    f7ac=0;
    f81e=0;
    f81d=0;
    leftGarage=0;
    leftTrain=0;
    f7a4=0;
    f7a5=0;
    D_08baff9c=0;
    if(cams[activeCam].target==0 && target==0)
        target=playerTable[currentPlayerIndex].ped;
    zoneFrame++;
    if(zoneFrame>6)zoneFrame=1;
    if(zoneFrame==6)zoneChecksOn=1;
    else zoneChecksOn=0;
    if(f7e0){ (void)0; }
    if(zoneChecksOn==1 || f7e0){
        if(playerZoneBit1())closeInZone=1;
        else closeInZone=0;
    }
    if(lookingAtPlayer==1){
        controllerForPlayer(0)->enableCamera();
        playerState()->visibility()|=0x80000;
    }
    if(!(D_08bb3e08|D_08bb3b81) && !idle){
        float carHeightTarget=0.0f;
        float pedHeightTarget=carHeightTarget;
        if(wasOnTrain==1){
            bool offTrain=false;
            if(!target->isVehicle())offTrain=true;
            else if(target->vehicleKind!=3)offTrain=true;
            if(offTrain){
                restore_08a1ca0c(this);
                leftTrain=1;
                wasOnTrain=0;
                resetCamera(this);
            }
        }
        if(playerState()->pedState()==50 || playerState()->state2==50){
            requestedMode_08bb3918=11;
            target=playerState();
        }else if(target->isVehicle()){
            if(target->vehicleKind==1 || target->vehicleKind==2){
                if(target->model!=278)flagFp=true;
            }
            if(delegate_0898d354(controllerForPlayer(0)) && !wideScreen && (lookingAtPlayer==1 || controller==3) && !f804){
                carZoom-=1.0f;
                if(carZoom==4.0f)carZoom-=1.0f;
                if(carZoom==1.0f && isModel173_08a1a8a8(target->model))carZoom-=1.0f;
            }
            if(!closeInZone){
                if(carZoom>5.0f)carZoom=0.0f;
                else if(carZoom<0.0f)carZoom=5.0f;
            }
            if(closeInZone && carZoom!=4.0f && carZoom!=0.0f)requestedMode_08bb3918=18;
            int kind=target->vehicleKind;
            if((kind==1 || kind==2) && target->model==278)kind=0;
            if(kind==5 || kind==4)kind=0;
            if(kind==8 || kind==9)kind=6;
            if(kind==0 || kind==6){
                Zone* stairs=0;
                if(kind==6 && playerZoneBit2()){
                    stairs=currentInteriorZone();
                    if(stairs)inStairs=true;
                }
                Vec where=target->getPosition();
                if(test_0896d754(&where)|inStairs){
                    if((!garageCamSet && lookingAtPlayer==1) || controller==3){if(U(garage)|U(stairs)){
                        targetPos=target->getPosition();
                        Vec zero;
                        bool foundGround;
                        if(garage){
                            if(garage->door1){
                                whichDoor=1;
                                doorPos1.x=garage->door1X;
                                doorPos1.y=garage->door1Y;
                                doorPos1.z=0.0f;
                                targetPos.z=0.0f;
                                // Computed and never used in the original too (the 8 VFPU instructions are
                                // there). keepF reproduces an unreferenced 16-byte slot at sp+0xd0.
                                // The original also has `mtc1 a0,f12` at +0x61c; magnitude() keeps it.
                                distance=(targetPos-doorPos1).magnitude();
                                keepF(float(distance));
                            }else if(garage->door2){
                                whichDoor=2;
                            }else{
                                whichDoor=1;
                                doorPos1.x=target->getPosition().x;
                                doorPos1.y=target->getPosition().y;
                                doorPos2.z=0.0f;
                            }
                        }else{
                            whichDoor=1;
                            doorPos1=cams[activeCam].source;
                            centre=Vec((stairs->x1+stairs->x2)/2,(stairs->y1+stairs->y2)/2,0.0f);
                            if((centre-doorPos1).magnitude2D()>15.0f){
                                found=true;
                                Vec direction=target->getPosition()-centre;
                                direction.z=0.0f;
                                direction.normalise();
                                pedHeightTarget=larger(stairs->x2-stairs->x1,stairs->y2-stairs->y1);
                                Vec probe=target->getPosition()+direction*(pedHeightTarget*2.0f);
                                if(!lineClear_088967ac(target->getPosition(),probe,true,false,false,false,false,false,true,false)){
                                    probe=target->getPosition()-direction*(pedHeightTarget*2.0f);
                                    if(!lineClear_088967ac(target->getPosition(),probe,true,false,false,false,false,false,true,false))
                                        found=false;
                                }
                                if(found)doorPos1=probe;
                            }
                        }
                        if(garage){
                            centre=Vec((garage->x1+garage->x2)*0.5f,(garage->y1+garage->y2)*0.5f,0.0f);
                        }else{
                            doorPos1.z=0.0f;
                            if(!stairs)centre=Vec(target->getPosition().x,target->getPosition().y,0.0f);
                        }
                        if(whichDoor==1)centreToDoor=doorPos1-centre;
                        else centreToDoor=doorPos2-centre;
                        pedHeightTarget=3.1f;
                        targetPos=target->getPosition();
                        ground=groundZ_08893460(targetPos.x,targetPos.y,targetPos.z,&foundGround);
                        if(!foundGround)ground=targetPos.z-0.2f;
                        centreToDoor.z=0.0f;
                        centreToDoor.normalise();
                        if(whichDoor==1){
                            if(!garage && stairs){
                                float reach=larger(stairs->x2-stairs->x1,stairs->y2-stairs->y1)*0.7f+3.75f;
                                camPos=centre+centreToDoor*reach;
                            }else camPos=doorPos1+centreToDoor*zoomSwitchDistance;
                        }else camPos=doorPos2+centreToDoor*zoomSwitchDistance;
                        camPos.z=ground+pedHeightTarget;
                        if(garage && garage->kind==5){
                            Vec corners[4];
                            Vec sides[4];
                            corners[0]=Vec(garage->x1,garage->y1,0.0f);
                            corners[1]=Vec(garage->x1,garage->y2,0.0f);
                            corners[2]=Vec(garage->x2,garage->y1,0.0f);
                            corners[3]=Vec(garage->x2,garage->y2,0.0f);
                            sides[0]=corners[0]+Vec((garage->x2-garage->x1)*0.5f,0.0f,0.0f);
                            sides[1]=corners[0]+Vec(0.0f,(garage->y2-garage->y1)*0.5f,0.0f);
                            sides[2]=corners[0]+Vec((garage->x2-garage->x1)*0.5f,garage->y2-garage->y1,0.0f);
                            sides[3]=corners[0]+Vec(garage->x2-garage->x1,(garage->y2-garage->y1)*0.5f,0.0f);
                            Vec middle((garage->x1+garage->x2)*0.5f,(garage->y1+garage->y2)*0.5f,0.0f);
                            int nearCorner=0;
                            int nearSide=0;
                            for(int i=1;i<4;i++){
                                if((corners[nearCorner]-targetPos).magnitudeSqr()>(corners[i]-targetPos).lengthSqr())nearCorner=i;
                                if(sub(sides[nearSide],targetPos).lengthSqr()>sub(sides[i],targetPos).lengthSqr())nearSide=i;
                            }
                            Vec out=sub(sides[nearSide],middle);
                            out.normalize();
                            camPos=sub(add(sides[nearSide],scaleBy(out,13.0f)),scaleBy(sub(sides[nearSide],corners[nearCorner]),0.7f));
                            bool foundFloor;
                            floor=groundZ_08893460(targetPos.x,targetPos.y,targetPos.z,&foundFloor);
                            if(!foundFloor)floor=targetPos.z-0.2f;
                            camPos.z=floor+f884*tan_08a1ab4c(cams[activeCam].fov*3.1415927f/180.0f*0.5f)+0.6f;
                        }
                        positionActionView(this,&camPos,construct_08a1ac10(&zero,0.0f,0.0f,0.0f));
                        garageCamSet=1;
                    }}
                    if((readByte_0896d890()|inStairs) && garageCamSet==1 && (lookingAtPlayer==1 || controller==3)){
                        if(U(garage)|U(stairs)){
                            requestedMode_08bb3918=15;
                            inGarage=1;
                        }
                    }else{
                        if(inGarage){
                            leftGarage=1;
                            inGarage=0;
                        }
                        requestedMode_08bb3918=18;
                    }
                }else{
                    if(inGarage){
                        leftGarage=1;
                        inGarage=0;
                    }
                    garageCamSet=0;
                    requestedMode_08bb3918=18;
                }
            }else if(kind==1 || kind==2)requestedMode_08bb3918=22;
            int index=leaf_08b01e00(target);
            int slot=0;
            viewIndex(this,index,&slot);
            if(carZoom==0.0f && !inGarage){
                f850=0.0f;
                requestedMode_08bb3918=16;
            }else if(carZoom==1.0f)f850=lowViewRange[slot];
            else if(carZoom==2.0f)f850=middleViewRange[slot];
            else if(carZoom==3.0f)f850=highViewRange[slot];
            if(carZoom==4.0f && !inGarage){
                f850=1.0f;
                requestedMode_08bb3918=1;
            }
            if(kind==0 && !inGarage){
                float height=member_08a1ad5c(colModel_08a1ad3c(readShort_08a1adb8(target)))->z-member_08a1ad54(colModel_08a1ad3c(readShort_08a1adb8(target)))->z;
                if(playerZoneBit4() && !(height<3.026f) && garage2==0){
                    requestedMode_08bb3918=16;
                    f7a4=1;
                }
            }
            if(requestedMode_08bb3918==1 && (playerZoneBit4() || cameraZoneBit8() || playerZoneBit8()))requestedMode_08bb3918=16;
            if(f820==1){
                if(f854<f880)f854=lesser_08a1a6a0(f880,f854+readFloat_08a1a71c()*0.12f);
                else f854=greaterValue_08a1a6c8(f880,f854-readFloat_08a1a71c()*0.12f);
            }else if(closeInZone){
                float closeIn=-0.65f;
                carHeightTarget=0.65f;
                if(f854<closeIn)f854=lesser_08a1a6a0(closeIn,f854+readFloat_08a1a71c()*0.12f);
                else f854=greaterValue_08a1a6c8(closeIn,f854-readFloat_08a1a71c()*0.12f);
            }else if(!f820){
                if(f854<f850)f854=lesser_08a1a6a0(f850,f854+readFloat_08a1a71c()*0.12f);
                else f854=greaterValue_08a1a6c8(f850,f854-readFloat_08a1a71c()*0.12f);
                if(carZoom==3.0f && f850==0.0f)f854=f850;
            }
            wellBuffer_08a1a730(carHeightTarget,&cams[activeCam].carHeightOffset,&cams[activeCam].carHeightSpeed,0.1f,0.25f,false);
            if(inWater_0899b1a8(&cams[activeCam])){
                if(!flagFp && !entityKind_08a1ada4(cams[activeCam].target))requestedMode_08bb3918=23;
            }else cams[activeCam].lastAboveWater.assign(cams[activeCam].source);
        }else if(entityKind_08a1ada4(target)){
            if(delegate_0898d354(controllerForPlayer(0)) && (lookingAtPlayer==1 || controller==3) && !f804 && !closeInZone && !f80c && !wideScreen && !D_08bb194c)
                pedZoom-=1.0f;
            if(pedZoom>3.0f)pedZoom=1.0f;
            else if(pedZoom<1.0f)pedZoom=3.0f;
            requestedMode_08bb3918=4;
            if(pedZoom==1.0f)f888=0.0f;
            else if(pedZoom==2.0f)f888=2.5f;
            else if(pedZoom==3.0f)f888=3.5f;
            if(*member_08a1ca04(playerState())==61 && target && readShort_08a1adb8(target)==246)f888=3.5f;
            if(f81f==1){
                if(f890<f88c)f890=lesser_08a1a6a0(f88c,f890+readFloat_08a1a71c()*0.12f);
                else f890=greaterValue_08a1a6c8(f88c,f890-readFloat_08a1a71c()*0.12f);
            }else if(closeInZone){
                f888=0.5f;
                pedHeightTarget=0.7f;
                if(f890<f888)f890=lesser_08a1a6a0(f888,f890+readFloat_08a1a71c()*0.12f);
                else f890=greaterValue_08a1a6c8(f888,f890-readFloat_08a1a71c()*0.12f);
            }else if(!f81f){
                if(f890<f888)f890=lesser_08a1a6a0(f888,f890+readFloat_08a1a71c()*0.12f);
                else f890=greaterValue_08a1a6c8(f888,f890-readFloat_08a1a71c()*0.12f);
                if(pedZoom==3.0f && f888==0.0f)f890=f888;
            }
            wellBuffer_08a1a730(pedHeightTarget,&cams[activeCam].pedHeightOffset,&cams[activeCam].pedHeightSpeed,0.1f,0.025f,false);
            Zone* stairs=0;
            if(playerZoneBit2()){
                stairs=currentInteriorZone();
                if(stairs)inStairs=true;
            }
            Vec where;
            if(test_0896d754(copy_08a1ac44(&where,member_08a1acdc(target)))|inStairs){
                if(!garageCamSet && lookingAtPlayer==1 && (U(garage)|inStairs)){
                    Vec zero;
                    if(garage){
                        targetPos.assign(*member_08a1acdc(target));
                        if(garage->door1){
                            whichDoor=1;
                            doorPos1.x=garage->door1X;
                            doorPos1.y=garage->door1Y;
                            doorPos1.z=0.0f;
                            targetPos.z=0.0f;
                            distance=sub(targetPos,doorPos1).length();   // unused, as above
                            keepF(float(distance));                     // unreferenced slot at sp+0x3a0
                        }else if(garage->door2){
                            whichDoor=2;
                        }else{
                            whichDoor=1;
                            doorPos1.x=member_08a1acdc(target)->x;
                            doorPos1.y=member_08a1acdc(target)->y;
                            doorPos2.z=0.0f;
                        }
                    }else{
                        whichDoor=1;
                        doorPos1.assign(cams[activeCam].source);
                        if(stairs){
                            centre.assign(*Vec().construct((stairs->x1+stairs->x2)/2,(stairs->y1+stairs->y2)/2,0.0f));
                            if(sub(centre,doorPos1).length2D()>15.0f){
                                bool found=true;
                                Vec direction=sub(*member_08a1acdc(target),centre);
                                direction.z=0.0f;
                                direction.normalize();
                                float size=greaterInt_08a1a8c8(stairs->x2-stairs->x1,stairs->y2-stairs->y1);
                                Vec probe=add(*member_08a1acdc(target),scale(size*2.0f,direction));
                                if(!lineClear_088967ac(*member_08a1acdc(target),probe,true,false,false,false,false,false,true,false)){
                                    probe.assign(sub(*member_08a1acdc(target),scale(size*2.0f,direction)));
                                    if(!lineClear_088967ac(*member_08a1acdc(target),probe,true,false,false,false,false,false,true,false))
                                        found=false;
                                }
                                if(found)doorPos1.assign(probe);
                            }
                        }
                    }
                    if(garage){
                        Vec middle;
                        centre.assign(*construct_08a1ac10(&middle,(garage->x1+garage->x2)*0.5f,(garage->y1+garage->y2)*0.5f,0.0f));
                    }else{
                        doorPos1.z=0.0f;
                        if(!stairs){
                            Vec middle;
                            centre.assign(*construct_08a1ac10(&middle,member_08a1acdc(target)->x,member_08a1acdc(target)->y,0.0f));
                        }
                    }
                    if(whichDoor==1)centreToDoor.assign(sub(doorPos1,centre));
                    else centreToDoor.assign(sub(doorPos2,centre));
                    margin=3.1f;
                    targetPos.assign(*member_08a1acdc(target));
                    bool foundGround;
                    ground=groundZ_08893460(targetPos.x,targetPos.y,targetPos.z,&foundGround);
                    if(!foundGround)ground=targetPos.z-0.2f;
                    centreToDoor.z=0.0f;
                    if(whichDoor==1){
                        if(!garage && inStairs){
                            centreToDoor.normalize();
                            if(stairs){
                                float reach=greaterInt_08a1a8c8(stairs->x2-stairs->x1,stairs->y2-stairs->y1)*0.7f+3.75f;
                                camPos.assign(add(centre,scale(reach,centreToDoor)));
                            }
                            else{
                                float reach=3.75f;
                                camPos.assign(add(doorPos1,scale(reach,centreToDoor)));
                            }
                        }else{
                            centreToDoor.normalize();
                            camPos.assign(add(doorPos1,scale(zoomSwitchDistance,centreToDoor)));
                        }
                    }else{
                        centreToDoor.normalize();
                        camPos.assign(add(doorPos2,scale(zoomSwitchDistance,centreToDoor)));
                    }
                    if(pedZoom==4.0f && !inStairs){
                        camPos.assign(centre);
                        camPos.z=member_08a1acdc(playerState())->z+2.1f+camPos.z;
                        if(garage && camPos.z>garage->x2)camPos.z=garage->x2;
                    }else camPos.z=margin+ground;
                    positionActionView(this,&camPos,construct_08a1ac10(&zero,0.0f,0.0f,0.0f));
                    garageCamSet=1;
                }
                if((readByte_0896d890()|inStairs) && lookingAtPlayer==1 && garageCamSet==1){
                    if(U(garage)|inStairs){
                        requestedMode_08bb3918=15;
                        inGarage=1;
                    }
                }else{
                    if(inGarage){
                        leftGarage=1;
                        inGarage=0;
                    }
                    requestedMode_08bb3918=4;
                }
            }else{
                if(inGarage){
                    leftGarage=1;
                    inGarage=0;
                }
                garageCamSet=0;
            }
            if(inWater_0899b1a8(&cams[activeCam])){
                if(entityKind_08a1ada4(cams[activeCam].target)==1)requestedMode_08bb3918=23;
            }else cams[activeCam].lastAboveWater.assign(cams[activeCam].source);
            if(pedZoom==4.0f && !playerZoneBit4() && !cameraZoneBit8() && !playerZoneBit8() && !f80c && !inGarage)requestedMode_08bb3918=37;
            if(f8b4!=0)requestedMode_08bb3918=f8b4;
            if(weaponMode!=0 && !inStairs){
                if(weaponMode==7 || weaponMode==8 || weaponMode==34 || weaponMode==45 || weaponMode==7 || weaponMode==46 || weaponMode==47 || leaf_089990e0(&cams[activeCam])){
                    if(*member_08a1ca04(playerTable[currentPlayerIndex].ped)==24){
                        if(requestedMode_08bb3918!=37 && !leaf_089990e0(&cams[activeCam])){
                            requestMode(4);
                        }else{
                            requestMode(weaponMode);
                        }
                    }else{
                        requestMode(weaponMode);
                    }
                }else if(requestedMode_08bb3918!=37){
                    margin=4.0f;
                    bool holding=false;
                    Vec pos;
                    copy_08a1ac44(&pos,member_08a1acdc(target));
                    Vec toFixed=sub(f8d0,pos);
                    Vec toSource=sub(cams[activeCam].source,pos);
                    if(!inGarage || !inStairs){
                        if(pedZoom==1.0f)margin=2.25f;
                        if(hasF81c_08a1e95c(playerState()) || (playerState()->fcbe&0x20)){
                            Entity* other=readWord_08a1e968(playerState());
                            if(other && (*member_08a1ca04(other)==58 || *member_08a1ca04(other)==57)){
                                holding=true;
                                COMPILED_OUT();
                            }else margin=D_08bb0118;
                            distance=sqrt_08a1abcc(toFixed.x*toFixed.x+toFixed.y*toFixed.y);
                            floor=angle_08a1adec(toSource.x,toSource.y);
                            requestedMode_08bb3918=weaponMode;
                            float reach=0.0f;
                            if(requestedMode_08bb3918==28 || requestedMode_08bb3918==11){if((!f82c || cams[activeCam].mode==35) && distance<margin && holding){
                                if(requestedMode_08bb3918==28)reach=5.0f;
                                else{
                                    reach=5.6f;
                                    COMPILED_OUT();
                                }
                                requestedMode_08bb3918=35;
                            }}
                            if(requestedMode_08bb3918==35){
                                if(!D_08bb0114){
                                    Vec source;
                                    ColPoint point;
                                    Entity* hit=0;
                                    source.assign(*member_08a1acdc(target));
                                    source.x+=cos_08a1ab28(floor)*reach;
                                    source.y+=sin_08a1aaa8(floor)*reach;
                                    source.z+=1.15f;
                                    if(processLine_0889786c(*member_08a1acdc(target),source,&point,&hit,true,false,false,true,false,true,true,false,false)){
                                        Vec at;
                                        Vec zero;
                                        positionActionView(this,copy3_08a1ac24(&at,identity_08a1ade4(&point)),construct_08a1ac10(&zero,0.0f,0.0f,0.0f));
                                    }else{
                                        Vec zero;
                                        positionActionView(this,&source,construct_08a1ac10(&zero,0.0f,0.0f,0.0f));
                                    }
                                    D_08bb0114=1;
                                }
                            }else D_08bb0114=0;
                        }
                    }
                }
            }
        }
    }
    bool startArrest=false;
    bool wasArrested=false;
    Entity* player=playerTable[currentPlayerIndex].ped;
    if(*member_08a1ca04(player)==65)D_08bb0115=1;
    else if(D_08bb0115){
        wasArrested=true;
        D_08bb0115=0;
    }
    if(lastState_08bb391c!=65 && *member_08a1ca04(player)==65){
        if(carZoom!=0.0f || !entityKind_08a1ad90(target))startArrest=true;
    }else startArrest=false;
    lastState_08bb391c=*member_08a1ca04(player);
    if(startArrest==1){
        MODE=32;
        savedMode_08bb3920=MODE;
        CAM.resetStatics=1;
    }else if(*member_08a1ca04(player)==65)MODE=savedMode_08bb3920;
    if(*member_08a1ca04(playerTable[currentPlayerIndex].ped)==58){
        if(CAM.mode==29)MODE=29;
        else{
            bool found=false;
            if(entityKind_08a1ada4(target)){
                Entity* ped=target;
                for(int i=0;i<ped->nearCount;i++){
                    if(ped->nearPeds[i] && *member_08a1ca04(ped->nearPeds[i])==54 && sub(*member_08a1acdc(ped->nearPeds[i]),*member_08a1acdc(ped)).length()<4.0f){
                        found=true;
                        MODE=32;
                        CAM.resetStatics=1;
                        break;
                    }
                }
            }
            if(!found){
                if(playerState() && readWord_08a1e970(playerState()) && readWord_08a1ae64(readWord_08a1e970(playerState()))==4)lookingAtPlayer=1;
                MODE=29;
                CAM.resetStatics=1;
            }
        }
    }
    if(f7e0==1){
        if(MODE!=4 && MODE!=34 && MODE!=7 && MODE!=8 && MODE!=46 && MODE!=47 && MODE!=11 && MODE!=28 && MODE!=35 && MODE!=18 && MODE!=3 && MODE!=22 && !D_08baffc4)
            alignPedView(this);
        MODE=fb20;
        CAM.mode=MODE;
        f814=1;
        CAM.resetStatics=1;
        CAM.fixedVector.assign(fixedVector);
        CAM.target=target;
        CAM.fixedSource.assign(fixedSource);
        CAM.fixedUp.assign(fixedUp);
        CAM.lookingAtVector=0;
        Vec zero;
        if(differentCoordinates(&cams[(activeCam+1)%2].lastAboveWater,construct_08a1ac10(&zero,0.0f,0.0f,0.0f)))
            CAM.lastAboveWater.assign(cams[(activeCam+1)%2].lastAboveWater);
        f7e0=0;
        CAM.resetStatics=1;
        if(target)registerReference(target,&target);
        if(CAM.target)registerReference(CAM.target,&CAM.target);
        f854=f850;
        f890=f888;
        f82c=0;
        fa59=0;
    }
    if(D_08bb2dd5)MODE=9;
    bool mayCinematic=true;
    if(target){
        if(!entityKind_08a1ad90(target)){
            if(pedZoom==5.0f)f7ad=1;
        }else if(carZoom==5.0f)f7ac=1;
    }
    if(wasOnTrain==1 || MODE==29 || MODE==29 || MODE==23 || MODE==28 || MODE==11 || MODE==7 || MODE==35 || MODE==8 || MODE==23 || MODE==32 || MODE==33 || MODE==34 || MODE==36 || MODE==39 || MODE==40 || MODE==42 || MODE==43 || MODE==41 || MODE==45 || MODE==46 || MODE==47 || controller==1 || leftGarage || inGarage)
        mayCinematic=false;
    if((f7ad && mayCinematic==1) || (f806 && !entityKind_08a1ad90(target)))cinema_08a1df50(this);
    else if((f7ac && mayCinematic==1) || f806){
        if(entityKind_08a1ad90(target) && leaf_08b01e00(target)==3)cinema_08a1e15c(this);
        else if(entityKind_08a1ad90(target) && (readWord_08a1ae64(target)==1 || readWord_08a1ae64(target)==2))cinema_08a1e2d0(this);
        else cinema_08a1e030(this);
    }else{
        if(inGarage && f7ac)flagS6=true;
        mayCinematic=false;
        clearByte_08a1e3fc(this);
    }
    if(lookingAtPlayer==1){
        if(MODE==1 || MODE==16 || MODE==37)flagS6=true;
        else if(MODE==18 || MODE==22){
            switch(CAM.mode){
            case 37:
            case 16:
            case 1:
                flagS6=true;
                break;
            }
        }else if(MODE==15){
            if(CAM.mode==1)flagS6=true;
        }
        if((MODE==11 || MODE==28) && target && entityKind_08a1ada4(target)){
            if(MODE==11 && CAM.mode==4){
                float angle;
                if(readWord_08a1e968(target)){
                    Vec toTarget=sub(*member_08a1acdc(readWord_08a1e968(target)),*member_08a1acdc(target));
                    angle=angle_08a1ab74(-toTarget.x,toTarget.y)-1.5707964f;
                }else angle=heading_08a1ace4(target)-1.5707964f;
                if(angle>CAM.beta+3.1415927f)angle-=6.2831855f;
                else if(angle<CAM.beta-3.1415927f)angle+=6.2831855f;
                if(abs_08a1a724(angle-CAM.beta)>D_08baff68*3.1415927f/180.0f)flagS6=true;
            }else flagS6=true;
        }
        if(escapeStreamLock && MODE==4 && CAM.mode==23)flagS6=true;
        else if(MODE==1){
            if(CAM.mode==37 || CAM.mode==29)flagS6=false;
        }else if(MODE==37){
            if(CAM.mode==1 || CAM.mode==29)flagS6=false;
        }
        if((MODE==16 || MODE==7 || MODE==34 || MODE==8 || MODE==39 || MODE==40 || MODE==42 || MODE==43 || MODE==41 || MODE==45 || MODE==32 || MODE==33 || MODE==46 || MODE==47) && entityKind_08a1ada4(target))
            flagS6=true;
        else if(MODE==15 && inGarage==1){
            if((CAM.mode==7 || CAM.mode==45 || CAM.mode==8 || CAM.mode==34 || CAM.mode==37 || inStairs || CAM.mode==16 || CAM.mode==39 || CAM.mode==40 || CAM.mode==42 || CAM.mode==43 || CAM.mode==41 || CAM.mode==46 || CAM.mode==47) && target && entityKind_08a1ad90(target))
                flagS6=true;
        }else if(MODE==4){
            bool aiming=false;
            if((CAM.mode==11 || CAM.mode==28) && !test_08906704(target))aiming=true;
            if(CAM.mode==16 || CAM.mode==7 || CAM.mode==34 || CAM.mode==8 || CAM.mode==29 || CAM.mode==32 || CAM.mode==33 || CAM.mode==30 || CAM.mode==39 || CAM.mode==40 || CAM.mode==42 || CAM.mode==43 || CAM.mode==41 || CAM.mode==45 || CAM.mode==1 || CAM.mode==37 || CAM.mode==46 || CAM.mode==47 || aiming || wasArrested){
                if(!leftGarage){
                    if(CAM.mode==7 || CAM.mode==8 || CAM.mode==34 || CAM.mode==16 || CAM.mode==39 || CAM.mode==40 || CAM.mode==42 || CAM.mode==43 || CAM.mode==41 || CAM.mode==45 || CAM.mode==47){
                        float angle=angle_08a1adec(CAM.frontX,CAM.frontY)-1.5707964f;
                        writeFloat_08a1e980(target,angle);
                        writeFloat_08a1e988(target,angle);
                    }
                    flagS6=true;
                    f81e=1;
                    if(CAM.mode==37){
                        Vec front=sub(CAM.source,*member_08a1acdc(playerState()));
                        front.z=0.0f;
                        front.normalize();
                        if(front.x==0.001f && front.y==0.001f)front.y=1.0f;
                        CAM.transitionBeta=angle_08a1adec(front.x,front.y);
                    }else CAM.transitionBeta=angle_08a1adec(CAM.frontX,CAM.frontY)+3.1415927f;
                }
            }
            if(f5a)flagS6=true;
        }else if(MODE==36){
            if(CAM.mode==16)flagS6=true;
        }else if(MODE==38)flagS6=true;
        else if(MODE==32 || MODE==33 || MODE==29)flagS6=true;
        else if(CAM.mode==29 && MODE!=29)flagS6=true;
        if(MODE!=CAM.mode && CAM.target==0)flagS6=true;
        if(inGarage && garage && (garage->kind==2 || garage->kind==3 || garage->kind==4) && entityKind_08a1ad90(target) && readShort_08a1adb8(target)==244 && MODE!=CAM.mode)
            flagS6=true;
        if((!f82c || flagS6==1) && MODE!=CAM.mode){
            if(flagS6==1){
                if(!inGarage || leftGarage){
                    if(MODE!=4 && MODE!=34 && MODE!=7 && MODE!=8 && MODE!=46 && MODE!=47 && MODE!=11 && MODE!=16 && MODE!=28 && MODE!=35 && !D_08baffc4)
                        alignPedView(this);
                }
                CAM.mode=MODE;
                f814=1;
                CAM.fixedVector.assign(fixedVector);
                CAM.target=target;
                CAM.fixedSource.assign(fixedSource);
                CAM.fixedUp.assign(fixedUp);
                CAM.lookingAtVector=lookingAtVector;
                CAM.lastAboveWater.assign(cams[(activeCam+1)%2].lastAboveWater);
                f854=f850;
                f890=f888;
                f82c=0;
                fa59=0;
                startInterScript=0;
                CAM.resetStatics=1;
                if(target)registerReference(target,&target);
                if(CAM.target)registerReference(CAM.target,&CAM.target);
            }else if(!f821){
                startTransition_08a2dfe0(this,MODE);
                if(target)registerReference(target,&target);
                if(CAM.target)registerReference(CAM.target,&CAM.target);
            }
        }else if(f82c && MODE!=CAM.mode){
            bool start=true;
            if(MODE==36 || CAM.mode==36)start=false;
            if(MODE==4 && CAM.mode==36)start=false;
            if(!f821 && lookingAtPlayer && f82c){
                Vec away;
                away.x=member_08a1acdc(playerState())->x-posX;
                away.y=member_08a1acdc(playerState())->y-posY;
                away.z=member_08a1acdc(playerState())->z-posZ;
                if(target && entityKind_08a1ada4(target) && away.length()>17.5f && (MODE==11 || MODE==28))f821=1;
            }
            if(f821==1)start=false;
            if(start){
                fa59=1;
                startTransition_08a2dfe0(this,MODE);
                if(target)registerReference(target,&target);
                if(CAM.target)registerReference(CAM.target,&CAM.target);
            }
        }else if(MODE==15 && target!=CAM.target && inGarage){
            if(!f82c)startTransition_08a2dfe0(this,MODE);
            else{
                fa59=1;
                startTransition_08a2dfe0(this,MODE);
            }
            if(target)registerReference(target,&target);
            if(CAM.target)registerReference(CAM.target,&CAM.target);
        }
    }else{
        bool cut=false;
        bool useWeapon=false;
        if(f823==1 || f824==1){
            if(MODE==16){
                if(CAM.mode!=MODE)cut=true;
            }else if((weaponMode==7 || weaponMode==16 || weaponMode==8) && test_0898d560(controllerForPlayer(0)) && f824){
                cut=true;
                useWeapon=cut;
            }else if(CAM.mode!=fb20){
                startInterScript=1;
                fb24=2;
                enableCamera_08a1ad7c(controllerForPlayer(0));
            }
        }
        if(!f82c && startInterScript==1 && fb24==1){
            MODE=fb20;
            startTransition_08a2dfe0(this,MODE);
            if(target)registerReference(target,&target);
            if(CAM.target)registerReference(CAM.target,&CAM.target);
        }else if(f82c && startInterScript==1 && fb24==1){
            MODE=fb20;
            fa59=1;
            startTransition_08a2dfe0(this,MODE);
            if(target)registerReference(target,&target);
            if(CAM.target)registerReference(CAM.target,&CAM.target);
        }else if((startInterScript==1 && fb24==2) || cut){
            f82c=0;
            fa59=0;
            if(f823==1 && MODE==16){
                setActiveMode(MODE);
            }else if(useWeapon){
                setActiveMode(weaponMode);
            }else{
                setActiveMode(fb20);
            }
            f814=1;
            CAM.resetStatics=1;
            CAM.fixedVector.assign(fixedVector);
            CAM.target=target;
            CAM.fixedSource.assign(fixedSource);
            CAM.fixedUp.assign(fixedUp);
            CAM.lookingAtVector=lookingAtVector;
            CAM.lastAboveWater.assign(cams[(activeCam+1)%2].lastAboveWater);
            f814=1;
            if(target)registerReference(target,&target);
            if(CAM.target)registerReference(CAM.target,&CAM.target);
            f854=f850;
            f890=f888;
        }
    }
    startInterScript=0;
    if(CAM.target==0)CAM.target=target;
    if(CAM.mode==17 || (entityKind_08a1ada4(target) && (CAM.mode==16 || CAM.mode==7 || CAM.mode==34 || CAM.mode==46 || CAM.mode==47 || CAM.mode==45 || CAM.mode==8)))
        playerState()->visibility()&=~0x80000;
    else playerState()->visibility()|=0x80000;
    bool restored=false;
    if(!mayCinematic && controller==3){
        detachCamera(this);
        restored=true;
        alignPedView(this);
    }
    if(previousMode!=CAM.mode || restored || CAM.mode==4 || CAM.mode==18){
        if(forward_0898d3f4(controllerForPlayer(0)) && (lookingAtPlayer==1 || controller==3) && !f804){
            if(controller==3){
                if(D_08baff9c==1)notifyLabelChanged(&service_08bb3bb8,180,0);
            }else notifyLabelChanged(&service_08bb3bb8,180,0);
        }
    }
}
