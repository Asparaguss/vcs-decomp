typedef unsigned int U;
extern "C" {
extern U nextNode(U);
extern void visitA(U, U);
extern void visitB(U, U);
void leaf_0890486c(U ctx, U node)
{
    U n = node;
    while (n) {
        U cur = n;
        n = nextNode(n);
        visitA(ctx, cur);
        visitB(ctx, cur);
    }
}
}
