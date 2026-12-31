typedef unsigned U;
struct Value { int type; union { float number; U bits; void* table; } data; };

// Values compare by type first. Numbers compare numerically, every other
// reference-like tag compares by the stored word, and nil is always equal.
extern "C" int sameScriptValue(const Value* a, const Value* b)
{
    int type = a->type;
    if (type != b->type) return 0;
    switch (type) {
    case 3: return a->data.number == b->data.number;
    case 1: return (a->data.bits ^ b->data.bits) == 0;
    case 2: return (a->data.bits ^ b->data.bits) == 0;
    case 0: return 1;
    default: return (a->data.bits ^ b->data.bits) == 0;
    }
}
