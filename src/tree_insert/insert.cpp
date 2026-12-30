#include "../vectors/store.hpp"
#include "../vectors/placement.hpp"
typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct TreeLink {
    U tag;
    TreeLink* parent;
    TreeLink* left;
    TreeLink* right;
};
extern "C" void leaf_08b6a6d4(TreeLink*,TreeLink**);
extern "C" void leaf_08b6a730(TreeLink*,TreeLink**);
namespace clean_tree_insert {
using clean_vectors::Kind;
using clean_heap::U;
using clean_heap::Byte;
using clean_heap::allocateBytes;
using clean_buckets::retryAllocation;
// The header is a distinct sentinel. Its parent is the root, and its
// children point to the two extremes. Keys are signed in this tree.
// Parent and side hints identify a free edge. A null first allocation
// retries and the caller requires a successful allocation or no return.
typedef TreeLink Link;
struct Tree { Link* header; U count; Link* marker(){return header;} };
struct Cursor { Link* node; };
static inline Link*& access(Link*& s){Link*& v=s;return v;}
static inline Link*& root(Tree* self){return access(self->header->parent);}
static inline Link*& leftmost(Tree* self){return access(self->header->left);}
static inline Link*& rightmost(Tree* self){return access(self->header->right);}
static inline Link*& parentLink(Link* p){return access(p->parent);}
static inline Link*& leftLink(Link* p){return access(p->left);}
static inline Link*& rightLink(Link* p){return access(p->right);}
extern "C" void balanceInsertion(Link*,Link*&);
static inline void* getBytes(U bytes)
{
    void* p=allocateBytes(bytes);
    if(!p)p=retryAllocation(bytes);
    return p;
}
static inline void* getCount(U count,U width)
{
    return count?getBytes(count*width):0;
}

namespace signed_tree {
typedef int Key;
struct Item {
    Key key;
    U value;
    Item(){}
    Item(const Item& x):key(x.key),value(x.value){}
};

struct Node : Link { Item item; };
static inline const Key& keyOf(const Item& x,const Kind&){return x.key;}
static inline bool less(const Key& a,const Key& b){return a<b;}
static inline Node* create(const Item& value){
    Node* p=static_cast<Node*>(getCount(1,sizeof(Node)));
    new(static_cast<void*>(p)) Node;
    new(static_cast<void*>(&p->item)) Item(value);
    return p;
}
extern "C" void insertSignedNode(Tree* self,Cursor* out,Link* forceLeft,Link* parentArg,const Item& value,Link* forceRightArg){
    Link* parent=parentArg;
    Link* forceRight=forceRightArg;
    Node* node;
    if(parent==self->header || (!forceRight && (forceLeft ||
       less(keyOf(value,Kind()),keyOf(static_cast<Node*>(parent)->item,Kind()))))){
        node=create(value);
        leftLink(parent)=node;
        if(parent==self->marker()){
            root(self)=node;
            rightmost(self)=node;
        }else if(parent==leftmost(self)){
            leftmost(self)=node;
        }
    }else{
        node=create(value);
        rightLink(parent)=node;
        if(parent==rightmost(self))rightmost(self)=node;
    }
    parentLink(node)=parent;
    leftLink(node)=0;
    rightLink(node)=0;
    balanceInsertion(node,root(self));
    ++self->count;
    out->node=node;
}
}
// The existing rotation leaves take the same TreeLink layout. Only the
// low byte of tag is a color (red 0, black 1). Preserve the upper bytes.
static inline Byte& color(Link* node){return *reinterpret_cast<Byte*>(&node->tag);}
extern "C" void balanceInsertion(Link* node,Link*& root){
    color(node)=0;
    while(node!=root && !color(node->parent)){
        if(node->parent==node->parent->parent->left){
            Link* other=node->parent->parent->right;
            if(other && !color(other)){
                color(node->parent)=1;
                color(other)=1;
                color(node->parent->parent)=0;
                node=node->parent->parent;
            }else{
                if(node==node->parent->right){
                    node=node->parent;
                    leaf_08b6a6d4(node,&root);
                }
                color(node->parent)=1;
                color(node->parent->parent)=0;
                leaf_08b6a730(node->parent->parent,&root);
            }
        }else{
            Link* other=node->parent->parent->left;
            if(other && !color(other)){
                color(node->parent)=1;
                color(other)=1;
                color(node->parent->parent)=0;
                node=node->parent->parent;
            }else{
                if(node==node->parent->left){
                    node=node->parent;
                    leaf_08b6a730(node,&root);
                }
                color(node->parent)=1;
                color(node->parent->parent)=0;
                leaf_08b6a6d4(node->parent->parent,&root);
            }
        }
    }
    color(root)=1;
}
}
