struct Service { char prefix[8]; signed char flags; };
extern "C" {
void rebuild_88b5bf8(Service*);
int check_88b6f30(Service*);
int formatPath(char*, const char*, ...);
void apply_88b62a4(Service*, char*, int);
void finish_88b707c(Service*);
extern const char g88b5d90_a;
extern const char g88b5d90_c;
extern const char g88b5d90_d;
}
extern "C" void refreshLists(Service* service) {
    if (!(service->flags & 8)) return;
    rebuild_88b5bf8(service);
    if (!check_88b6f30(service)) return;
    char path[256];
    formatPath(path, &g88b5d90_a, "0123456789abcdef", &g88b5d90_c, &g88b5d90_d);
    apply_88b62a4(service, path, 1);
    finish_88b707c(service);
}
