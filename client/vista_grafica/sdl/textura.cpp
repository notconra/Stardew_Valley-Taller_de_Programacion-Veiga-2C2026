#include "textura.h"

#include <stdexcept>
#include <string>

#include "superficie.h"

Textura::Textura() : textura(nullptr) {
}

Textura::Textura(const std::string& ruta, SDL_Renderer* renderer)
    : textura(cargarTextura(ruta, renderer)) {
}

Textura::Textura(SDL_Texture* textura_existente) : textura(textura_existente) {
}

Textura::~Textura() {
    if (textura) {
        SDL_DestroyTexture(textura);
    }
}

Textura::Textura(Textura&& otra) noexcept : textura(otra.textura) {
    otra.textura = nullptr;
}

Textura& Textura::operator=(Textura&& otra) noexcept {
    if (this != &otra) {
        if (textura) {
            SDL_DestroyTexture(textura);
        }
        textura = otra.textura;
        otra.textura = nullptr;
    }
    return *this;
}

SDL_Texture* Textura::ptr() const {
    return textura;
}

SDL_Texture* Textura::cargarTextura(const std::string& ruta, SDL_Renderer* renderer) {
    Superficie surface(ruta);
    SDL_Texture* t = SDL_CreateTextureFromSurface(renderer, surface.ptr());
    if (!t) {
        throw std::runtime_error("no se pudo crear la textura de " + ruta + ": " + SDL_GetError());
    }
    return t;
}
