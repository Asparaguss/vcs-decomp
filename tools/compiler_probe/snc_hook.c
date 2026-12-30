/* Diagnostic hook DLL for a private copy of SN Systems PSP SNC 1.2.7503.0 pspcor.exe.
 * Logs CG_Schedule, GRA_Color, Spill_LR and LRA_AssignReg decisions; optional
 * SNC_FORCE_FILE rules ("name [pass] [sched] [reg] [lra_reg]") allow what-if experiments.
 * Research only: matches produced under this hook are NOT valid checkpoint matches.
 */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define BASE 0x400000u
#define P(rva) ((void *)((uintptr_t)hModule + (rva)))

static HMODULE hModule;
static FILE *logf;
static int installed, which_hooks = 15;
static uint32_t *sched_val; /* 0x4cd3a0 */
static uint32_t *reg_val;   /* 0x4cd2c8 */

struct force_rule {
    char name[80];
    int pass, sched, reg, lra_reg;
    struct force_rule *next;
};
static struct force_rule *rules;

static const char *current_name(void) {
    uint32_t p = *(uint32_t *)0x5032bc;
    if (p) {
        p = *(uint32_t *)(p + 4);
        if (p) {
            p = *(uint32_t *)p;
            if (p) return (const char *)(*(uint32_t *)p);
        }
    }
    return "";
}

static void load_rules(void) {
    const char *path = getenv("SNC_FORCE_FILE");
    if (!path) return;
    FILE *f = fopen(path, "r");
    if (!f) return;
    char line[256];
    while (fgets(line, sizeof line, f)) {
        char name[80];
        int pass = -1, sched = -1, reg = -1, lra = -1;
        if (line[0] == '#' || line[0] == '\n') continue;
        if (sscanf(line, "%79s %d %d %d %d", name, &pass, &sched, &reg, &lra) < 2) continue;
        struct force_rule *r = (struct force_rule *)calloc(1, sizeof *r);
        strncpy(r->name, name, sizeof r->name - 1);
        r->pass = pass; r->sched = sched; r->reg = reg; r->lra_reg = lra;
        r->next = rules; rules = r;
    }
    fclose(f);
}

static void hook_init(void) {
    const char *env = getenv("SNC_HOOK_LOG");
    hModule = GetModuleHandleA(NULL);
    sched_val = (uint32_t *)P(0xcd3a0);
    reg_val = (uint32_t *)P(0xcd2c8);
    env = getenv("SNC_HOOKS"); if (env) which_hooks = atoi(env);
    logf = fopen(getenv("SNC_HOOK_LOG") ? getenv("SNC_HOOK_LOG") : "snc_hook.log", "a");
    load_rules();
    if (logf) {
        fprintf(logf, "== snc_hook attached base=%p sched=%u reg=%u\n",
                (void *)hModule, *sched_val, *reg_val);
        fflush(logf);
    }
}

/* Stub: pushad; pushfd; push esp; call handler; add esp,4; popfd; popad; jmp tramp.
 * Handler receives pointer to saved flags; pushad register frame starts at arg+4.
 */
#define FRAME(arg) ((uint32_t *)((uint8_t *)(arg) + 4))
#define ENTRY_ESP(frame) ((uint32_t *)((uint8_t *)(frame) + 0x20))

static void on_schedule(uint32_t *arg) {
    uint32_t *frame = FRAME(arg), *esp = ENTRY_ESP(frame);
    uint32_t pass = esp[2], pu = frame[7];
    const char *name = current_name();
    int want_sched = -1, want_reg = -1;
    for (struct force_rule *r = rules; r; r = r->next) {
        if (strstr(name, r->name) && (r->pass < 0 || r->pass == (int)pass)) {
            if (r->sched >= 0) want_sched = r->sched;
            if (r->reg >= 0) want_reg = r->reg;
        }
    }
    if (want_sched >= 0) *sched_val = (uint32_t)want_sched;
    if (want_reg >= 0) *reg_val = (uint32_t)want_reg;
    if (logf) {
        fprintf(logf, "CG_Schedule: pass=%u pu=%08x sched=%u reg=%u name=%.48s\n",
                pass, pu, *sched_val, *reg_val, name);
        fflush(logf);
    }
}

static void on_gra(uint32_t *arg) {
    uint32_t *f = FRAME(arg);
    if (logf) {
        fprintf(logf, "GRA_Color: eax=%08x ecx=%08x esi=%08x sched=%u reg=%u\n",
                f[7], f[6], f[1], *sched_val, *reg_val);
        fflush(logf);
    }
}

static void on_spill(uint32_t *arg) {
    uint32_t *f = FRAME(arg);
    if (logf) {
        fprintf(logf, "Spill_LR: eax=%08x ecx=%08x edx=%08x\n", f[7], f[6], f[5]);
        fflush(logf);
    }
}

static void on_lra_assign(uint32_t *arg) {
    uint32_t *frame = FRAME(arg), *esp = ENTRY_ESP(frame);
    uint32_t reg = esp[2], lr = esp[1];
    const char *name = current_name();
    for (struct force_rule *r = rules; r; r = r->next) {
        if (r->lra_reg >= 0 && strstr(name, r->name)) { esp[2] = (uint32_t)r->lra_reg; break; }
    }
    if (logf) {
        fprintf(logf, "LRA_AssignReg: reg=%u lr=%08x name=%.48s -> reg=%u\n",
                reg, lr, name, esp[2]);
        fflush(logf);
    }
}

static void install_hook(uint32_t rva, unsigned stolen, void (*handler)(uint32_t *)) {
    uint8_t *target = (uint8_t *)P(rva);
    uint8_t *tramp = (uint8_t *)VirtualAlloc(NULL, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    uint8_t *stub = (uint8_t *)VirtualAlloc(NULL, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    uint8_t saved[16];
    DWORD old;
    int p = 0;

    memcpy(saved, target, stolen);
    memcpy(tramp, saved, stolen);
    tramp[stolen] = 0xe9;
    *(int32_t *)(tramp + stolen + 1) = (int32_t)((uintptr_t)(target + stolen) - (uintptr_t)(tramp + stolen + 5));

    stub[p++] = 0x60; /* pushad */
    stub[p++] = 0x9c; /* pushfd */
    stub[p++] = 0x54; /* push esp */
    stub[p++] = 0xe8; /* call handler */
    *(int32_t *)(stub + p) = (int32_t)((uintptr_t)handler - (uintptr_t)(stub + p + 4));
    p += 4;
    stub[p++] = 0x83; stub[p++] = 0xc4; stub[p++] = 0x04; /* add esp,4 */
    stub[p++] = 0x9d; /* popfd */
    stub[p++] = 0x61; /* popad */
    stub[p++] = 0xe9; /* jmp tramp */
    *(int32_t *)(stub + p) = (int32_t)((uintptr_t)tramp - (uintptr_t)(stub + p + 4));
    p += 4;

    VirtualProtect(target, 5, PAGE_EXECUTE_READWRITE, &old);
    target[0] = 0xe9;
    *(int32_t *)(target + 1) = (int32_t)((uintptr_t)stub - (uintptr_t)(target + 5));
    VirtualProtect(target, 5, old, &old);
}

BOOL APIENTRY DllMain(HMODULE h, DWORD reason, LPVOID reserved) {
    (void)h; (void)reserved;
    if (reason == DLL_PROCESS_ATTACH && !installed) {
        installed = 1;
        hook_init();
        if (which_hooks & 1) install_hook(0x2741c, 5, on_schedule);   /* CG_Schedule */
        if (which_hooks & 2) install_hook(0x5b057, 5, on_gra);        /* GRA_Color */
        if (which_hooks & 4) install_hook(0x58a61, 8, on_spill);      /* Spill_LR */
        if (which_hooks & 8) install_hook(0x736bf, 7, on_lra_assign); /* LRA_AssignReg */
    } else if (reason == DLL_PROCESS_DETACH && logf) {
        fclose(logf);
    }
    return TRUE;
}
