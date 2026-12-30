// Borrowed prefix of the session for this dispatch only.
typedef unsigned Word;
struct PreloadSession {
    Word words[13]; // word 6 holds the selection
    unsigned char variant;
    unsigned char reserved;
    unsigned short selectedModel;
};
typedef char validPreloadPrefix[sizeof(PreloadSession) == 0x38 ? 1 : -1];
extern "C" {
Word readWord_08adc754(const Word*);
void requestById(int, unsigned, const char*);

void preloadSessionModels(const PreloadSession* session) {
    switch (static_cast<int>(readWord_08adc754(session->words))) {
    case 6:
        switch (session->variant) {
        case 0:
            requestById(197, 5, 0);
            requestById(212, 5, 0);
            requestById(259, 5, 0);
            requestById(215, 5, 0);
            break;
        case 1:
            requestById(233, 5, 0);
            requestById(212, 5, 0);
            requestById(258, 5, 0);
            requestById(261, 5, 0);
            break;
        case 2:
            requestById(198, 5, 0);
            requestById(215, 5, 0);
            requestById(191, 5, 0);
            requestById(233, 5, 0);
            break;
        }
        break;
    case 0:
        switch (session->variant) {
        case 0:
            requestById(205, 5, 0);
            requestById(270, 5, 0);
            requestById(198, 5, 0);
            requestById(275, 5, 0);
            break;
        case 1:
            requestById(186, 5, 0);
            requestById(212, 5, 0);
            requestById(233, 5, 0);
            requestById(270, 5, 0);
            break;
        }
        break;
    }
}
}
