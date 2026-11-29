#include "gestor_texturas_personaje.h"

#include <stdexcept>
#include <string>

#include "../sdl/superficie.h"

namespace {

constexpr const char* RUTA_CUERPO_MASCULINO = "Assets/Characters/Farmer/farmer_base.png";
constexpr const char* RUTA_CUERPO_FEMENINO = "Assets/Characters/Farmer/farmer_girl_base.png";
constexpr const char* RUTA_HOJA_PIELES = "Assets/Characters/Farmer/skinColors.png";
constexpr int ANCHO_HOJA_CUERPO_PX = 288;
const SDL_Color COLOR_BASE_OJOS{104, 43, 15, 255};

}  // namespace

SDL_Texture* GestorTexturasPersonaje::obtener_o_crear_cuerpo(
    const EstadoJugador& jugador, SDL_Renderer* renderer) {
    auto iterador = texturas_cuerpo_por_jugador.find(jugador.id_jugador);
    if (iterador != texturas_cuerpo_por_jugador.end()) {
        return iterador->second.ptr();
    }

    auto resultado = texturas_cuerpo_por_jugador.emplace(
        jugador.id_jugador,
        crear_textura_cuerpo(jugador.apariencia, renderer));

    return resultado.first->second.ptr();
}

int GestorTexturasPersonaje::ancho_hoja_cuerpo() const {
    return ANCHO_HOJA_CUERPO_PX;
}

bool GestorTexturasPersonaje::mismo_color(
    Uint8 r, Uint8 g, Uint8 b, const SDL_Color& esperado) const {
    return r == esperado.r && g == esperado.g && b == esperado.b;
}

Textura GestorTexturasPersonaje::crear_textura_cuerpo(
    const AparienciaPersonaje& apariencia, SDL_Renderer* renderer) const {
    const char* ruta = apariencia.es_femenino ? RUTA_CUERPO_FEMENINO : RUTA_CUERPO_MASCULINO;
    Superficie superficie_cruda(ruta);

    Superficie superficie_cuerpo(
        SDL_ConvertSurfaceFormat(superficie_cruda.ptr(), SDL_PIXELFORMAT_RGBA32, 0));
    if (superficie_cuerpo.ptr() == nullptr) {
        throw std::runtime_error(
            std::string("No se pudo convertir el formato de la imagen ") + ruta + ": " +
            SDL_GetError());
    }

    SDL_Surface* cuerpo = superficie_cuerpo.ptr();
    SDL_PixelFormat* formato = cuerpo->format;

    // Aplicar tono de piel
    if (apariencia.indice_piel > 0) {
        Superficie superficie_pieles(RUTA_HOJA_PIELES);

        Superficie superficie_pieles_rgba(
            SDL_ConvertSurfaceFormat(superficie_pieles.ptr(), SDL_PIXELFORMAT_RGBA32, 0));
        if (superficie_pieles_rgba.ptr() == nullptr) {
            throw std::runtime_error(
                std::string("No se pudo convertir el formato de la hoja de pieles: ") +
                SDL_GetError());
        }

        SDL_Surface* pieles = superficie_pieles_rgba.ptr();
        if (apariencia.indice_piel < pieles->h) {
            Uint32* pixeles_piel = static_cast<Uint32*>(pieles->pixels);
            int paso_fila_pieles = pieles->pitch / sizeof(Uint32);

            SDL_Color base_sombra{0, 0, 0, 255};
            SDL_Color base_medio{0, 0, 0, 255};
            SDL_Color base_brillo{0, 0, 0, 255};
            SDL_GetRGBA(
                pixeles_piel[0],
                pieles->format,
                &base_sombra.r,
                &base_sombra.g,
                &base_sombra.b,
                &base_sombra.a);
            SDL_GetRGBA(
                pixeles_piel[1],
                pieles->format,
                &base_medio.r,
                &base_medio.g,
                &base_medio.b,
                &base_medio.a);
            SDL_GetRGBA(
                pixeles_piel[2],
                pieles->format,
                &base_brillo.r,
                &base_brillo.g,
                &base_brillo.b,
                &base_brillo.a);

            int indice_fila = apariencia.indice_piel * paso_fila_pieles;
            SDL_Color dest_sombra{0, 0, 0, 255};
            SDL_Color dest_medio{0, 0, 0, 255};
            SDL_Color dest_brillo{0, 0, 0, 255};
            SDL_GetRGBA(
                pixeles_piel[indice_fila + 0],
                pieles->format,
                &dest_sombra.r,
                &dest_sombra.g,
                &dest_sombra.b,
                &dest_sombra.a);
            SDL_GetRGBA(
                pixeles_piel[indice_fila + 1],
                pieles->format,
                &dest_medio.r,
                &dest_medio.g,
                &dest_medio.b,
                &dest_medio.a);
            SDL_GetRGBA(
                pixeles_piel[indice_fila + 2],
                pieles->format,
                &dest_brillo.r,
                &dest_brillo.g,
                &dest_brillo.b,
                &dest_brillo.a);

            Uint32* pixeles_cuerpo = static_cast<Uint32*>(cuerpo->pixels);
            int total_pixeles = (cuerpo->pitch / sizeof(Uint32)) * cuerpo->h;

            for (int i = 0; i < total_pixeles; ++i) {
                Uint8 r = 0;
                Uint8 g = 0;
                Uint8 b = 0;
                Uint8 a = 0;
                SDL_GetRGBA(pixeles_cuerpo[i], formato, &r, &g, &b, &a);

                if (a == 0) {
                    continue;
                }

                if (mismo_color(r, g, b, base_sombra)) {
                    pixeles_cuerpo[i] =
                        SDL_MapRGBA(formato, dest_sombra.r, dest_sombra.g, dest_sombra.b, a);
                } else if (mismo_color(r, g, b, base_medio)) {
                    pixeles_cuerpo[i] =
                        SDL_MapRGBA(formato, dest_medio.r, dest_medio.g, dest_medio.b, a);
                } else if (mismo_color(r, g, b, base_brillo)) {
                    pixeles_cuerpo[i] =
                        SDL_MapRGBA(formato, dest_brillo.r, dest_brillo.g, dest_brillo.b, a);
                }
            }
        }
    }

    // Aplicar color de ojos
    Uint32* pixeles_cuerpo = static_cast<Uint32*>(cuerpo->pixels);
    int total_pixeles = (cuerpo->pitch / sizeof(Uint32)) * cuerpo->h;

    for (int i = 0; i < total_pixeles; ++i) {
        Uint8 r = 0;
        Uint8 g = 0;
        Uint8 b = 0;
        Uint8 a = 0;
        SDL_GetRGBA(pixeles_cuerpo[i], formato, &r, &g, &b, &a);

        if (a == 0) {
            continue;
        }

        if (mismo_color(r, g, b, COLOR_BASE_OJOS)) {
            pixeles_cuerpo[i] = SDL_MapRGBA(
                formato,
                apariencia.color_ojos.rojo,
                apariencia.color_ojos.verde,
                apariencia.color_ojos.azul,
                a);
        }
    }

    Textura textura_cuerpo(SDL_CreateTextureFromSurface(renderer, cuerpo));
    if (textura_cuerpo.ptr() == nullptr) {
        throw std::runtime_error(std::string("No se pudo crear textura cuerpo: ") + SDL_GetError());
    }

    return textura_cuerpo;
}
