typedef unsigned char Byte;
typedef unsigned U;
struct Raster { void* cached; };
struct Texture { Raster* raster; };
struct Tint { Byte r, g, b, a; };
union Color { Tint tint; U value; };
struct Text { char *first, *end, *limit; };
struct Commands { char data[12]; };
struct Widget {
    Byte base[12];
    int x, y, width, height;
    Byte unused[8];
    const U* methods;
    Byte padding[8];
    Byte visible;
    Text label;
    int xOffset, yOffset;
    Color normal, highlight;
    float widthScale, scale;
    U alignment, unused2;
    short font;
    Commands lists[7];
};
struct Board : Widget {
    Texture* images[9];
    Text names[9];
    Text slot;
};
struct Box { float x0, y0, x1, y1; };

extern "C" {
extern Byte* service_08bb3454;
void drawCaption(Widget*);
void createService_08b65e44();
signed char readSignedbyte_089c6f60(const Byte*);
void setRadarState(int, Raster*);
Box* initRect(Box*, float, float, float, float);
void emitBox(const Box*, const Tint*);
}
struct SettingsOps {
    static inline Byte* settings()
    {
        if (!service_08bb3454) createService_08b65e44();
        return service_08bb3454;
    }
};

extern "C" void drawBoard_088b933c(Board* self)
{
    drawCaption(self);
    int selected = readSignedbyte_089c6f60(SettingsOps::settings());
    if (selected < 0 || selected >= 9) return;
    else {
        int i = 0;
        Texture** image = self->images;
        for (; i < 9; ++i, ++image) {
            setRadarState(1, (*image)->raster);
            int split = 4;
            bool first = i <= split;
            int x, y;
            if (first) {
                x = self->x + i * ((self->width - 45) / split);
                y = self->y;
            } else {
                x = self->x + (i - split - 1) * ((self->width + 45) / split);
                y = self->y + self->height - 45;
            }
            Box box;
            initRect(&box, x, y, x + 45, y + 45);
            if (i == selected) {
                Color tint = self->highlight;
                emitBox(&box, &tint.tint);
            } else {
                Color tint = self->normal;
                emitBox(&box, &tint.tint);
            }
            {
                Tint e1, e2;
            }
        }
    }
}
