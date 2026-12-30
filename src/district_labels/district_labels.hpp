#pragma once
#include "../screen_labels/screen_labels.hpp"
#include "../display_users/display_users.hpp"
#include "../clients/clients.hpp"
using clean_clients::district;
using clean_clients::showDistrict;
extern "C" {
void writeWord_089bb280(U*,U);
void writeWord_089bb288(U*,U);
void writeWord_089bb290(U*,U);
U readWord_089babb4(const U*);
void writeScriptArguments(ScriptThread*,U*,short);
char* copyTextureName(char*,const char*);
}
