#ifndef SUPERFICIE_H
#define SUPERFICIE_H

#include <SDL2/SDL.h>

#include <string>

class Superficie {
public:
    explicit Superficie(const std::string& ruta);
    explicit Superficie(SDL_Surface* superficie_existente);
    ~Superficie();

    Superficie(const Superficie&) = delete;
    Superficie& operator=(const Superficie&) = delete;

    SDL_Surface* ptr() const;

private:
    SDL_Surface* cargar_superficie(const std::string& ruta);

    SDL_Surface* superficie;
};

#endif
