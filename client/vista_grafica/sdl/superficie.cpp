#include "superficie.h"

#include <SDL2/SDL_image.h>

#include <stdexcept>
#include <string>

Superficie::Superficie(const std::string& ruta) : superficie(cargar_superficie(ruta)) {
}

Superficie::Superficie(SDL_Surface* superficie_existente) : superficie(superficie_existente) {
}

Superficie::~Superficie() {
    if (superficie != nullptr) {
        SDL_FreeSurface(superficie);
    }
}

SDL_Surface* Superficie::ptr() const {
    return superficie;
}

SDL_Surface* Superficie::cargar_superficie(const std::string& ruta) {
    SDL_Surface* cargada = IMG_Load(ruta.c_str());
    if (cargada == nullptr) {
        throw std::runtime_error("no se pudo cargar la imagen " + ruta + ": " + IMG_GetError());
    }
    return cargada;
}
