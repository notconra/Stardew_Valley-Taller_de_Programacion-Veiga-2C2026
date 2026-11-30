#include "cache_de_texto.h"

#include <string>
#include <utility>

#include "../sdl/superficie.h"

constexpr size_t MAXIMO_DE_ENTRADAS = 600;

CacheDeTexto::CacheDeTexto(SDL_Renderer* renderer_de_dibujo, TTF_Font* fuente_a_usar)
    : renderer(renderer_de_dibujo), fuente(fuente_a_usar) {
}

const TexturaDeTexto* CacheDeTexto::obtener(const std::string& texto, SDL_Color color) {
    if (texto.empty()) {
        return nullptr;
    }

    std::string clave;
    clave.push_back(static_cast<char>(color.r));
    clave.push_back(static_cast<char>(color.g));
    clave.push_back(static_cast<char>(color.b));
    clave.push_back(static_cast<char>(color.a));
    clave += texto;

    const auto it = texturas.find(clave);
    if (it != texturas.end()) {
        return &it->second;
    }

    TexturaDeTexto entrada = rasterizar(texto, color);
    if (entrada.textura.ptr() == nullptr) {
        return nullptr;
    }

    auto resultado = texturas.emplace(std::move(clave), std::move(entrada));
    return &resultado.first->second;
}

TexturaDeTexto CacheDeTexto::rasterizar(const std::string& texto, SDL_Color color) const {
    TexturaDeTexto resultado;
    Superficie superficie(TTF_RenderUTF8_Blended(fuente, texto.c_str(), color));
    if (superficie.ptr() != nullptr) {
        SDL_Texture* textura_sdl = SDL_CreateTextureFromSurface(renderer, superficie.ptr());
        if (textura_sdl != nullptr) {
            resultado.textura = Textura(textura_sdl);
            resultado.ancho = superficie.ptr()->w;
            resultado.alto = superficie.ptr()->h;
        }
    }
    return resultado;
}

void CacheDeTexto::liberar_si_excede_el_limite() {
    if (texturas.size() > MAXIMO_DE_ENTRADAS) {
        texturas.clear();
    }
}
