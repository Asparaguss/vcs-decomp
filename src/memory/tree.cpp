#include "allocator.hpp"
namespace clean_heap {
extern "C" Block* rightmostBlock(Block* root){
    Block* current=root;
    while(current->links.right)current=current->links.right;
    return current;
}

// A search can pass the depth cutoff while it has no candidate.
extern "C" Block* searchSpan(Block* root,U payload){
    if(payload<sizeof(Block)-PAYLOAD_OFFSET)payload=sizeof(Block)-PAYLOAD_OFFSET;
    U remainder=(payload+PAYLOAD_OFFSET)%64;
    if(remainder){
        remainder=64-remainder;
        payload+=remainder;
    }
    Block* current=root;
    Block* fit=0;
    for(U depth=0;!fit || depth<15;depth++){
        if(current->size-PAYLOAD_OFFSET<payload){
            if(current->links.right)current=current->links.right;
            else break;
        }else{
            if(current->links.left){
                fit=current;
                current=current->links.left;
            }else{
                fit=current;
                break;
            }
        }
    }
    return fit;
}

// Each owner points directly at the parent field holding this node.
extern "C" void insertSpan(Block* node,Block** root){
    node->links.left=node->links.right=0;
    if(!*root){
        node->links.owner=root;
        *root=node;
        return;
    }
    Block* p=*root;
    for(;;){
        if(node->size<p->size){
            if(!p->links.left){
                p->links.left=node;
                node->links.owner=&p->links.left;
                return;
            }
            p=p->links.left;
        }else{
            if(!p->links.right){
                p->links.right=node;
                node->links.owner=&p->links.right;
                return;
            }
            p=p->links.right;
        }
    }
}

extern "C" void detachSpan(Block* node){
    Block* a=node->links.left;
    Block* b=node->links.right;
    if(!a){
        *node->links.owner=b;
        if(b)node->links.right->links.owner=node->links.owner;
    }else if(!b){
        *node->links.owner=a;
        a->links.owner=node->links.owner;
    }else if(a->links.right){
        Block* replacement=a->links.right;
        while(replacement->links.right){
            a=replacement;
            replacement=replacement->links.right;
        }
        a->links.right=replacement->links.left;
        if(a->links.right)a->links.right->links.owner=&a->links.right;
        replacement->links=node->links;
        node->links.right->links.owner=&replacement->links.right;
        node->links.left->links.owner=&replacement->links.left;
        *node->links.owner=replacement;
    }else{
        a->links.right=b;
        b->links.owner=&a->links.right;
        a->links.owner=node->links.owner;
        *node->links.owner=a;
    }
}
}
