extern "C" {
extern unsigned D_0888b2f0;
struct TimeField { char pad[1452]; float value; };
void setTime_08889cf8(TimeField* self, unsigned index)
{
    if(index<9){
        self->value=(float)D_0888b2f0;
    }
}
}
