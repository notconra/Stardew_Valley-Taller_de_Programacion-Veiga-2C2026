#include "cursor_del_juego.h"

#include <stdexcept>
#include <string>

#include "superficie.h"

CursorDelJuego::CursorDelJuego() : cursor(nullptr) {
    Superficie imagen(RUTA_ASSET);
    cursor = SDL_CreateColorCursor(imagen.ptr(), 0, 0);
    if (cursor == nullptr) {
        throw std::runtime_error(std::string("no se pudo crear el cursor: ") + SDL_GetError());
    }
    SDL_SetCursor(cursor);
}

CursorDelJuego::~CursorDelJuego() {
    if (cursor != nullptr) {
        SDL_SetCursor(SDL_GetDefaultCursor());
        SDL_FreeCursor(cursor);
    }
}
