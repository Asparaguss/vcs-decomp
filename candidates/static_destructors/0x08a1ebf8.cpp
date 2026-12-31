typedef unsigned int U;

struct Record_08e762a0 {
    char data[0xb0];
};

extern "C" {
void clearHooks(void*,U,U,void (*)(void*,U),U,U);
void destroyRecord_08a1b978(void*,U);
extern Record_08e762a0 records_08e762a0[6];

void destroyRecords_08a1ebf8()
{
    clearHooks(records_08e762a0,6,sizeof(Record_08e762a0),destroyRecord_08a1b978,0,0);
}
}
