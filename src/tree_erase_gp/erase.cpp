#include "../vectors/store.hpp"
typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct TreeLink {
    U tag;
    TreeLink* parent;
    TreeLink* left;
    TreeLink* right;
};
extern "C" void leaf_08b6a6d4(TreeLink*,TreeLink**);
extern "C" void leaf_08b6a730(TreeLink*,TreeLink**);

namespace clean_tree_erase {
typedef TreeLink Link;
static inline B& color(Link* node){return *reinterpret_cast<B*>(&node->tag);}
static inline Link* minimum(Link* node){
    while(node->left)node=node->left;
    return node;
}
static inline Link* maximum(Link* node){
    while(node->right)node=node->right;
    return node;
}

// The requested non-header link is in a valid red-black tree. Its header
// owns the three distinct reference slots. Only the low tag byte is color.
// Relink a successor instead of copying payloads. Storage and node count
// belong to the caller, which receives the original detached link.
extern "C" Link* balanceErasure(Link* node,Link*& root,Link*& first,Link*& last){
    Link* removed=node;
    Link* child;
    Link* parent;
    if(!removed->left)child=removed->right;
    else if(!removed->right)child=removed->left;
    else{
        removed=removed->right;
        while(removed->left)removed=removed->left;
        child=removed->right;
    }
    if(removed!=node){
        node->left->parent=removed;
        removed->left=node->left;
        if(removed!=node->right){
            parent=removed->parent;
            if(child)child->parent=removed->parent;
            removed->parent->left=child;
            removed->right=node->right;
            node->right->parent=removed;
        }else parent=removed;
        if(root==node)root=removed;
        else if(node->parent->left==node)node->parent->left=removed;
        else node->parent->right=removed;
        removed->parent=node->parent;
        B old=color(node);
        B next=color(removed);
        color(removed)=old;
        color(node)=next;
        removed=node;
    }else{
        parent=removed->parent;
        if(child)child->parent=removed->parent;
        if(root==node)root=child;
        else if(node->parent->left==node)node->parent->left=child;
        else node->parent->right=child;
        if(first==node){
            if(!node->right)first=node->parent;
            else first=minimum(child);
        }
        if(last==node){
            if(!node->left)last=node->parent;
            else last=maximum(child);
        }
    }
    if(color(removed)!=0){
        while(child!=root && (!child || color(child)==1)){
            if(child==parent->left){
                Link* other=parent->right;
                if(!color(other)){
                    color(other)=1;
                    color(parent)=0;
                    leaf_08b6a6d4(parent,&root);
                    other=parent->right;
                }
                if((!other->left || color(other->left)==1) &&
                   (!other->right || color(other->right)==1)){
                    color(other)=0;
                    child=parent;
                    parent=parent->parent;
                }else{
                    if(!other->right || color(other->right)==1){
                        if(other->left)color(other->left)=1;
                        color(other)=0;
                        leaf_08b6a730(other,&root);
                        other=parent->right;
                    }
                    color(other)=color(parent);
                    color(parent)=1;
                    if(other->right)color(other->right)=1;
                    leaf_08b6a6d4(parent,&root);
                    break;
                }
            }else{
                Link* other=parent->left;
                if(!color(other)){
                    color(other)=1;
                    color(parent)=0;
                    leaf_08b6a730(parent,&root);
                    other=parent->left;
                }
                if((!other->right || color(other->right)==1) &&
                   (!other->left || color(other->left)==1)){
                    color(other)=0;
                    child=parent;
                    parent=parent->parent;
                }else{
                    if(!other->left || color(other->left)==1){
                        if(other->right)color(other->right)=1;
                        color(other)=0;
                        leaf_08b6a6d4(other,&root);
                        other=parent->left;
                    }
                    color(other)=color(parent);
                    color(parent)=1;
                    if(other->left)color(other->left)=1;
                    leaf_08b6a730(parent,&root);
                    break;
                }
            }
        }
        if(child)color(child)=1;
    }
    return removed;
}

using clean_heap::releaseBytes;

struct Tree { Link* header; U count; };
static inline Link*& access(Link*& slot){Link*& link=slot;return link;}

// Only the common links are needed here. Visit the right subtree
// before its parent, then continue with the saved left child.
// The caller owns the header sentinel and resets the count.

// Signed word key and one word value, 24-byte node.
extern "C" void clearSignedLinks(Tree* self,Link* node){
    while(node){
        clearSignedLinks(self,access(node->right));
        Link* left=access(node->left);
        if(node)releaseBytes(reinterpret_cast<B*>(node));
        node=left;
    }
}

// Unsigned halfword key and a pointer, 24-byte node.
extern "C" void clearHalfLinks(Tree* self,Link* node){
    while(node){
        clearHalfLinks(self,access(node->right));
        Link* left=access(node->left);
        if(node)releaseBytes(reinterpret_cast<B*>(node));
        node=left;
    }
}
}
