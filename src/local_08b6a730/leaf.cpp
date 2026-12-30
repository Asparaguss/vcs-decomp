typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct TreeLink {
    U tag;
    TreeLink* parent;
    TreeLink* left;
    TreeLink* right;
};
extern "C" void leaf_08b6a730(TreeLink* node, TreeLink** root)
{
    TreeLink* child = node->left;
    node->left = child->right;
    if (child->right)
        child->right->parent = node;
    child->parent = node->parent;
    if (node == *root)
        *root = child;
    else if (node == node->parent->right)
        node->parent->right = child;
    else
        node->parent->left = child;
    child->right = node;
    node->parent = child;
}
