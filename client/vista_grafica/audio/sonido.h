#ifndef SONIDO_H
#define SONIDO_H

#include <SDL2/SDL_mixer.h>

#include <string>

class Sonido {
public:
    explicit Sonido(const std::string& ruta);
    ~Sonido();

    Sonido(const Sonido&) = delete;
    Sonido& operator=(const Sonido&) = delete;

    Mix_Chunk* ptr() const;

private:
    Mix_Chunk* cargar_chunk(const std::string& ruta);

    Mix_Chunk* chunk;
};

#endif
