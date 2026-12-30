extern "C" { extern int A; extern char* B; }
extern "C" unsigned testScriptEntry(){ if (A != 0 && *reinterpret_cast<int*>(reinterpret_cast<int>(B) + A) == 1) return 1; return 0; }
