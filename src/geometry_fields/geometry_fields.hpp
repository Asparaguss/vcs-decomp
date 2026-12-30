#pragma once
#include "../clump_list/clump.hpp"
namespace clean_geometry {
using clean_clump::Object;
using clean_clump::ModelVisitor;
using clean_clump::visitModelObjects;
using clean_atomic::Level;
using clean_atomic::retainInstance;
using clean_atomic::dropInstance;
using clean_table::Table;
using clean_table::Entry;
using clean_table::Attachment;
extern "C" {
void retainField(void*,int,int);
void forgetField(void*,int);
void* retainGeometry(void*,int);
void* releaseGeometry(void*,int);
}
}
