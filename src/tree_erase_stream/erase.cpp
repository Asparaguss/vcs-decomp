#include "../vectors/store.hpp"
typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct TreeLink {
    U tag;
    TreeLink* parent;
    TreeLink* left;
    TreeLink* right;
};
namespace clean_tree_unlink {
typedef TreeLink Link;
using clean_heap::releaseBytes;

struct Tree { Link* header; U count; };
static inline Link*& access(Link*& slot){Link*& link=slot;return link;}

// Only the common links are needed here. Visit the right subtree
// before its parent, then continue with the saved left child.
// The caller owns the header sentinel and resets the count.

// Signed word key, value and trailing byte, 28-byte node.
extern "C" void clearTaggedLinks(Tree* self,Link* node){
    while(node){
        clearTaggedLinks(self,access(node->right));
        Link* left=access(node->left);
        if(node)releaseBytes(reinterpret_cast<B*>(node));
        node=left;
    }
}

// Unsigned word key and one word value, 24-byte node.
extern "C" void clearWordLinks(Tree* self,Link* node){
    while(node){
        clearWordLinks(self,access(node->right));
        Link* left=access(node->left);
        if(node)releaseBytes(reinterpret_cast<B*>(node));
        node=left;
    }
}
}
