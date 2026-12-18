#pragma once
#include <string>

struct SpInfo {
    bool found = false;    // o app do Spotify esta aberto
    bool playing = false;
    std::string title, artist, album;
    std::string cover;     // arquivo da capa do album (vazio: nenhuma)
    int coverVersion = 0;  // muda quando a capa muda
};

void spStart(const std::string& dir);
void spStop();
void spBeat();  // chame a cada quadro: sem isso por 3 s a thread para
SpInfo spGet();
enum { SP_PLAY = 1, SP_PAUSE = 2, SP_NEXT = 3, SP_PREV = 4, SP_TOGGLE = 5 };
void spCommand(int c);
