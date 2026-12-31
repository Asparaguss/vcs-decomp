struct Vec2 { float x; float y; };
extern "C" Vec2* copyVec2_08905ae4(Vec2* self, const Vec2* source)
{
    self->x = source->x;
    self->y = source->y;
    return self;
}
