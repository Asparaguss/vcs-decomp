extern "C" {
extern char D_0888a0b0_block[64];
extern char D_0888a0c4_block[64];
struct SubsystemBlock { char pad[8]; int state; };
extern SubsystemBlock D_0888a128_blk;
extern int D_0888b21c;
extern int D_0888b220;
extern int D_0888b224;
extern int sub_08836f4c4(void*,int,int,int);
extern int sub_08836f41c(void*,int,int,int,int);
void startSubsystem_0888a0d8()
{
    D_0888b21c=-1;
    D_0888b220=sub_08836f4c4(D_0888a0b0_block,0x200,0,0);
    D_0888b224=sub_08836f41c(D_0888a0c4_block,0,1,1,0);
    D_0888a128_blk.state=-1;
}
}
