typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct TreeLink {
    U tag;
    TreeLink* parent;
    TreeLink* left;
    TreeLink* right;
};
extern "C" void leaf_08b6a6d4(TreeLink* node, TreeLink** root)
{
    TreeLink* child = node->right;
    node->right = child->left;
    if (child->left)
        child->left->parent = node;
    child->parent = node->parent;
    if (node == *root)
        *root = child;
    else if (node == node->parent->left)
        node->parent->left = child;
    else
        node->parent->right = child;
    child->left = node;
    node->parent = child;
}
