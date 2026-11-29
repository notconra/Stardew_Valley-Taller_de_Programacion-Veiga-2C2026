#include "sonido.h"

#include <stdexcept>
#include <string>

Sonido::Sonido(const std::string& ruta) : chunk(cargar_chunk(ruta)) {
}

Sonido::~Sonido() {
    if (chunk != nullptr) {
        Mix_FreeChunk(chunk);
    }
}

Mix_Chunk* Sonido::ptr() const {
    return chunk;
}

Mix_Chunk* Sonido::cargar_chunk(const std::string& ruta) {
    Mix_Chunk* cargado = Mix_LoadWAV(ruta.c_str());
    if (cargado == nullptr) {
        throw std::runtime_error("no se pudo cargar el sonido '" + ruta + "': " + Mix_GetError());
    }
    return cargado;
}
