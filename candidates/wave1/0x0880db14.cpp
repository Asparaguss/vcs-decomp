struct Radar {
    char pad[4224];
    float table[3][100][2];
};
extern "C" void resetRadarTable(Radar* r)
{
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 100; ++j) {
            r->table[i][j][0] = 3.4028234663852886e38f;
            r->table[i][j][1] = 3.4028234663852886e38f;
        }
}
