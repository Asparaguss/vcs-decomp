extern "C" {
extern void* service_08bb344c;
void createService_08b65d8c();
int sub_08a54ed4(void*);
void* controllerForPlayer(int);
int leaf_0898c008(void*);
void sub_088739ec(void*,int);
}
extern "C" void sub_08873ef4(void* self)
{
    if (leaf_0898c008(controllerForPlayer(0)) ||
        (service_08bb344c || (createService_08b65d8c(), false),
         sub_08a54ed4(service_08bb344c) == 0))
        sub_088739ec(self,1);
}
