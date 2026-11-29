#include "catalogo_de_estampas.h"

#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#include "propiedad_de_casilla.h"

const std::map<TipoEstampa, DefinicionEstampa>& CatalogoDeEstampas::obtener_mapa_estampas() {
    static const std::map<TipoEstampa, DefinicionEstampa> MAPA_ESTAMPAS = []() {
        const DefinicionEstampa ESTAMPA_ESTANQUE_NATURAL = {
            TipoEstampa::ESTANQUE_NATURAL,
            "Estanque",
            6,
            6,
            {// Capa de Suelo (Agua profunda sombreada, nenúfares y rocas del este de Farm.tmx)
             CasillaEstampa{
                 0,
                 0,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_NOROESTE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 1,
                 0,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_NORTE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 2,
                 0,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_NORTE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 3,
                 0,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_NORTE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 4,
                 0,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_NORESTE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},

             CasillaEstampa{
                 0,
                 1,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_OESTE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 1,
                 1,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_SOMBRA,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 2,
                 1,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_SOMBRA,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 3,
                 1,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_SOMBRA,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 4,
                 1,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_ESTE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 5,
                 1,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_NORESTE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},

             CasillaEstampa{
                 0,
                 2,
                 CatalogoDeEstampas::TILE_AGUA_ESTANQUE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 1,
                 2,
                 CatalogoDeEstampas::TILE_AGUA_NENUFAR,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 2,
                 2,
                 CatalogoDeEstampas::TILE_AGUA_ESTANQUE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 3,
                 2,
                 CatalogoDeEstampas::TILE_AGUA_ONDAS,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 4,
                 2,
                 CatalogoDeEstampas::TILE_AGUA_FONDO,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 5,
                 2,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_ESTE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},

             CasillaEstampa{
                 0,
                 3,
                 CatalogoDeEstampas::TILE_AGUA_ESTANQUE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 1,
                 3,
                 CatalogoDeEstampas::TILE_AGUA_ROCA,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 2,
                 3,
                 CatalogoDeEstampas::TILE_AGUA_ESTANQUE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 3,
                 3,
                 CatalogoDeEstampas::TILE_AGUA_ESTANQUE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 4,
                 3,
                 CatalogoDeEstampas::TILE_AGUA_ESTANQUE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 5,
                 3,
                 CatalogoDeEstampas::TILE_AGUA_BORDE_ESTE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},

             CasillaEstampa{
                 0,
                 4,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_SUR,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 1,
                 4,
                 CatalogoDeEstampas::TILE_AGUA_BORDE_ESTE,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 2,
                 4,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_SUR,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 3,
                 4,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_SUR,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 4,
                 4,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_SUR,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 5,
                 4,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_SUR,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},

             CasillaEstampa{
                 1,
                 5,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_SUR,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 2,
                 5,
                 CatalogoDeEstampas::TILE_AGUA_BORDE_SUR,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 3,
                 5,
                 CatalogoDeEstampas::TILE_AGUA_NENUFAR,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 4,
                 5,
                 CatalogoDeEstampas::TILE_AGUA_PROFUNDA_SUR,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::BLOQUEA},

             // Capa de Estructuras (Ribera de tierra curva contorneando el estanque)
             CasillaEstampa{
                 0,
                 0,
                 CatalogoDeEstampas::TILE_RIBERA_NOROESTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 1,
                 0,
                 CatalogoDeEstampas::TILE_RIBERA_NORTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 2,
                 0,
                 CatalogoDeEstampas::TILE_RIBERA_NORTE_SALIENTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 3,
                 0,
                 CatalogoDeEstampas::TILE_RIBERA_NORTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 4,
                 0,
                 CatalogoDeEstampas::TILE_RIBERA_NORESTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},

             CasillaEstampa{
                 0,
                 1,
                 CatalogoDeEstampas::TILE_RIBERA_OESTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 1,
                 1,
                 CatalogoDeEstampas::TILE_DETALLE_TIERRA_AGUA,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 2,
                 1,
                 CatalogoDeEstampas::TILE_RIBERA_CURVA,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 3,
                 1,
                 CatalogoDeEstampas::TILE_RIBERA_CURVA,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 4,
                 1,
                 CatalogoDeEstampas::TILE_RIBERA_INTERNA_NORESTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 5,
                 1,
                 CatalogoDeEstampas::TILE_RIBERA_NORESTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},

             CasillaEstampa{
                 0,
                 2,
                 CatalogoDeEstampas::TILE_RIBERA_OESTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 5,
                 2,
                 CatalogoDeEstampas::TILE_RIBERA_ESTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},

             CasillaEstampa{
                 0,
                 3,
                 CatalogoDeEstampas::TILE_RIBERA_OESTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 5,
                 3,
                 CatalogoDeEstampas::TILE_RIBERA_ESTE_VERTICAL,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},

             CasillaEstampa{
                 0,
                 4,
                 CatalogoDeEstampas::TILE_RIBERA_SUROESTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 1,
                 4,
                 CatalogoDeEstampas::TILE_RIBERA_INTERNA_SUROESTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 3,
                 4,
                 CatalogoDeEstampas::TILE_DETALLE_TIERRA_AGUA,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 4,
                 4,
                 CatalogoDeEstampas::TILE_RIBERA_INTERNA_SURESTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 5,
                 4,
                 CatalogoDeEstampas::TILE_RIBERA_SURESTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},

             CasillaEstampa{
                 1,
                 5,
                 CatalogoDeEstampas::TILE_RIBERA_SUROESTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 2,
                 5,
                 CatalogoDeEstampas::TILE_RIBERA_SUR,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 3,
                 5,
                 CatalogoDeEstampas::TILE_RIBERA_SUR,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 4,
                 5,
                 CatalogoDeEstampas::TILE_RIBERA_SURESTE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA}}};

        const DefinicionEstampa ESTAMPA_CAMINO_RECTO_HORIZONTAL = {
            TipoEstampa::CAMINO_RECTO_HORIZONTAL,
            "Camino Recto [R]",
            3,
            3,
            {CasillaEstampa{0, 0, 610, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 610, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 610, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 2, 674, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 2, 674, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 674, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA}}};

        const DefinicionEstampa ESTAMPA_CAMINO_RECTO_VERTICAL = {
            TipoEstampa::CAMINO_RECTO_VERTICAL,
            "Camino Vertical",
            3,
            3,
            {CasillaEstampa{0, 0, 641, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 643, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 641, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 1, 643, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 2, 641, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 2, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 643, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA}}};

        const DefinicionEstampa ESTAMPA_CAMINO_UNION_T_NORTE = {
            TipoEstampa::CAMINO_UNION_T_NORTE,
            "Unión T [R]",
            3,
            3,
            {CasillaEstampa{0, 0, 706, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 705, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 2, 674, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 2, 674, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 674, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA}}};

        const DefinicionEstampa ESTAMPA_CAMINO_UNION_T_SUR = {
            TipoEstampa::CAMINO_UNION_T_SUR,
            "Unión T-Sur",
            3,
            3,
            {CasillaEstampa{0, 0, 610, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 610, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 610, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 2, 707, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 2, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 739, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA}}};

        const DefinicionEstampa ESTAMPA_CAMINO_UNION_T_OESTE = {
            TipoEstampa::CAMINO_UNION_T_OESTE,
            "Unión T-Oeste",
            3,
            3,
            {CasillaEstampa{0, 0, 706, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 643, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 1, 643, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 2, 707, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 2, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 643, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA}}};

        const DefinicionEstampa ESTAMPA_CAMINO_UNION_T_ESTE = {
            TipoEstampa::CAMINO_UNION_T_ESTE,
            "Unión T-Este",
            3,
            3,
            {CasillaEstampa{0, 0, 641, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 705, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 641, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 2, 641, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 2, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 739, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA}}};

        const DefinicionEstampa ESTAMPA_CAMINO_CRUZ = {
            TipoEstampa::CAMINO_CRUZ,
            "Cruce de Caminos",
            3,
            3,
            {CasillaEstampa{0, 0, 706, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 705, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 2, 707, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 2, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 739, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA}}};

        const DefinicionEstampa ESTAMPA_CAMINO_ESQUINA_NOROESTE = {
            TipoEstampa::CAMINO_ESQUINA_NOROESTE,
            "Esquina [R]",
            3,
            3,
            {CasillaEstampa{0, 0, 609, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 610, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 610, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 641, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 2, 641, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 2, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 739, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA}}};

        const DefinicionEstampa ESTAMPA_CAMINO_ESQUINA_NORESTE = {
            TipoEstampa::CAMINO_ESQUINA_NORESTE,
            "Esquina Noreste",
            3,
            3,
            {CasillaEstampa{0, 0, 610, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 610, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 611, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 1, 643, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 2, 707, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 2, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 643, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA}}};

        const DefinicionEstampa ESTAMPA_CAMINO_ESQUINA_SUDOESTE = {
            TipoEstampa::CAMINO_ESQUINA_SUDOESTE,
            "Esquina Sudoeste",
            3,
            3,
            {CasillaEstampa{0, 0, 641, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 705, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 641, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 2, 673, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 2, 674, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 674, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA}}};

        const DefinicionEstampa ESTAMPA_CAMINO_ESQUINA_SUDESTE = {
            TipoEstampa::CAMINO_ESQUINA_SUDESTE,
            "Esquina Sudeste",
            3,
            3,
            {CasillaEstampa{0, 0, 706, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 643, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 1, 737, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 1, 643, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 2, 674, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 2, 674, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 675, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA}}};

        const DefinicionEstampa ESTAMPA_FAROLA_URBANA = {
            TipoEstampa::FAROLA_URBANA,
            "Farol",
            1,
            4,
            {CasillaEstampa{
                 0,
                 0,
                 CatalogoDeEstampas::TILE_FAROLA_LINTERNA,
                 TipoCapa::FRENTE,
                 PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{
                 0,
                 1,
                 CatalogoDeEstampas::TILE_FAROLA_CUELLO,
                 TipoCapa::FRENTE,
                 PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{
                 0,
                 2,
                 CatalogoDeEstampas::TILE_FAROLA_POSTE,
                 TipoCapa::FRENTE,
                 PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{
                 0,
                 3,
                 CatalogoDeEstampas::TILE_FAROLA_BASE,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA}}};

        const DefinicionEstampa ESTAMPA_CASA_CELESTE = {
            TipoEstampa::CASA_CELESTE,
            "Casa Celeste",
            8,
            11,
            {CasillaEstampa{2, 0, 11, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{3, 0, 12, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 1, 43, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{3, 1, 44, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{4, 1, 45, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 2, 74, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 75, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{3, 2, 76, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{4, 2, 77, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{5, 2, 78, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 3, 105, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 3, 106, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 3, 107, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{3, 3, 108, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{4, 3, 109, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{5, 3, 110, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{6, 3, 111, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 4, 137, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 4, 138, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 4, 139, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{3, 4, 140, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{4, 4, 141, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{5, 4, 142, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{6, 4, 143, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{7, 4, 144, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 5, 169, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 5, 170, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 5, 171, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{3, 5, 172, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{4, 5, 173, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{5, 5, 174, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{6, 5, 175, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{7, 5, 176, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 6, 201, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 6, 202, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 6, 203, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{3, 6, 204, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{4, 6, 205, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{5, 6, 206, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{6, 6, 207, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{7, 6, 208, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 7, 233, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 7, 234, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 7, 235, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{3, 7, 236, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{4, 7, 237, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{5, 7, 238, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{6, 7, 239, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{7, 7, 240, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 8, 265, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 8, 266, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 8, 267, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{3, 8, 268, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{4, 8, 269, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{5, 8, 270, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{6, 8, 271, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{7, 8, 272, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 9, 297, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 9, 298, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 9, 299, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{3, 9, 300, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{4, 9, 301, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{5, 9, 302, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{6, 9, 303, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{7, 9, 304, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 10, 329, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 10, 330, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 10, 331, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{3, 10, 332, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{4, 10, 333, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{5, 10, 334, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{6, 10, 335, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{7, 10, 336, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA}}};

        const DefinicionEstampa ESTAMPA_TRAILER_PAM = {
            TipoEstampa::TRAILER_PAM,
            "Casa Rodante",
            8,
            4,
            {CasillaEstampa{0, 0, 655, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 656, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 657, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{3, 0, 658, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{4, 0, 659, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{5, 0, 660, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{6, 0, 661, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{7, 0, 662, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 687, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 1, 688, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 1, 689, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{3, 1, 690, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{4, 1, 691, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{5, 1, 692, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{6, 1, 693, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{7, 1, 694, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 2, 719, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 2, 720, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 2, 721, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{3, 2, 722, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{4, 2, 723, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{5, 2, 724, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{6, 2, 725, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{7, 2, 726, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 3, 751, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 3, 752, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 3, 753, TipoCapa::SUELO, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{3, 3, 754, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{4, 3, 755, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{5, 3, 756, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{6, 3, 757, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{7, 3, 758, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA}}};

        const DefinicionEstampa ESTAMPA_MERCADO_MESA_FRUTAS = {
            TipoEstampa::MERCADO_MESA_FRUTAS,
            "Mesa de Frutas",
            5,
            3,
            {CasillaEstampa{0, 0, 1871u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 1872u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 1873u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{3, 0, 1874u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{4, 0, 1875u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 1903u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 1, 1904u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 1, 1905u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{3, 1, 1906u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{4, 1, 1907u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 2, 1935u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 2, 1936u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 2, 1937u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{3, 2, 1938u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{4, 2, 1939u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA}}};

        const DefinicionEstampa ESTAMPA_MERCADO_MOSTRADOR_IZQUIERDO = {
            TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO,
            "Mostrador Principal [R]",
            6,
            4,
            {CasillaEstampa{5, 0, 921u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{5, 1, 953u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 2, 980u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 2, 981u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 982u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{3, 2, 2147484629u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{4, 2, 2147484628u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{5, 2, 985u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 3, 1012u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 3, 1013u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 3, 1014u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{3, 3, 1015u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{4, 3, 2147484660u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 5,
                 3,
                 2147485749u,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA}}};

        const DefinicionEstampa ESTAMPA_MERCADO_MOSTRADOR_DERECHO = {
            TipoEstampa::MERCADO_MOSTRADOR_DERECHO,
            "Mostrador Derecho [R]",
            6,
            4,
            {CasillaEstampa{0, 0, 921u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 2147484601u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 2, 2147484633u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 2, 980u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 981u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{3, 2, 2147484630u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{4, 2, 2147484629u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{5, 2, 2147484628u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 3, 2101u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 3, 1012u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 3, 1013u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{3, 3, 2147484662u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{4, 3, 2147484661u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 5,
                 3,
                 2147484660u,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA}}};

        const DefinicionEstampa ESTAMPA_MERCADO_PUESTO_IZQUIERDO = {
            TipoEstampa::MERCADO_PUESTO_IZQUIERDO,
            "Puesto de Atención [R]",
            3,
            4,
            {CasillaEstampa{0, 0, 2005u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 2007u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 2037u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 1, 2039u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 2, 2069u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 2, 2070u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 2071u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 3, 2101u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 3, 2102u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 3, 2103u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA}}};

        const DefinicionEstampa ESTAMPA_MERCADO_PUESTO_DERECHO = {
            TipoEstampa::MERCADO_PUESTO_DERECHO,
            "Puesto Derecho [R]",
            3,
            4,
            {CasillaEstampa{0, 0, 2147485655u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 2147485653u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 2147485687u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 1, 2147485685u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 2, 2147485719u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 2, 2070u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 2, 2147485717u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 3, 2147485751u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 3, 2147485750u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 2,
                 3,
                 2147485749u,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA}}};

        const DefinicionEstampa ESTAMPA_MERCADO_ESTANTERIA_IZQUIERDA = {
            TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA,
            "Estantería Comercial [R]",
            6,
            3,
            {CasillaEstampa{0, 0, 2147484608u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 2147484607u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 2147484606u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{3, 0, 2147484605u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{4, 0, 2147484604u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{5, 0, 2147484603u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 2147484640u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 1, 2147484639u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 1, 2147484638u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{3, 1, 2147484637u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{4, 1, 2147484636u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{5, 1, 2147484635u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 2, 2147484672u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 2, 2147484671u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 2, 2147484670u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{3, 2, 2147484670u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{4, 2, 2147484668u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 5,
                 2,
                 2147484667u,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA}}};

        const DefinicionEstampa ESTAMPA_MERCADO_ESTANTERIA_DERECHA = {
            TipoEstampa::MERCADO_ESTANTERIA_DERECHA,
            "Estantería Derecha [R]",
            6,
            3,
            {CasillaEstampa{0, 0, 955u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 956u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{2, 0, 957u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{3, 0, 958u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{4, 0, 959u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{5, 0, 960u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 987u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 1, 988u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 1, 989u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{3, 1, 990u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{4, 1, 991u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{5, 1, 992u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{0, 2, 1019u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 2, 1020u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 2, 1022u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{3, 2, 1022u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{4, 2, 1023u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{5, 2, 1024u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA}}};

        const DefinicionEstampa ESTAMPA_MERCADO_PLANTA_MACETA = {
            TipoEstampa::MERCADO_PLANTA_MACETA,
            "Planta en Maceta",
            1,
            2,
            {CasillaEstampa{0, 0, 332u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 364u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA}}};

        const DefinicionEstampa ESTAMPA_CAVERNA_POZO_AGUA = {
            TipoEstampa::CAVERNA_POZO_AGUA,
            "Pozo de Agua",
            3,
            2,
            {CasillaEstampa{0, 0, 263u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 0, 264u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{2, 0, 265u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 0,
                 1,
                 0x40000000u | 263u,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 1,
                 1,
                 0x40000000u | 264u,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{
                 2,
                 1,
                 0x40000000u | 265u,
                 TipoCapa::ESTRUCTURAS,
                 PropiedadDeCasilla::BLOQUEA}}};

        const DefinicionEstampa ESTAMPA_CAVERNA_PUENTE_MADERA = {
            TipoEstampa::CAVERNA_PUENTE_MADERA,
            "Tablas de Madera",
            3,
            3,
            {CasillaEstampa{0, 0, 241u, TipoCapa::SUELO, PropiedadDeCasilla::DECORABLE},
             CasillaEstampa{1, 0, 242u, TipoCapa::SUELO, PropiedadDeCasilla::DECORABLE},
             CasillaEstampa{2, 0, 243u, TipoCapa::SUELO, PropiedadDeCasilla::DECORABLE},
             CasillaEstampa{0, 1, 257u, TipoCapa::SUELO, PropiedadDeCasilla::DECORABLE},
             CasillaEstampa{1, 1, 258u, TipoCapa::SUELO, PropiedadDeCasilla::DECORABLE},
             CasillaEstampa{2, 1, 259u, TipoCapa::SUELO, PropiedadDeCasilla::DECORABLE},
             CasillaEstampa{0, 2, 273u, TipoCapa::SUELO, PropiedadDeCasilla::DECORABLE},
             CasillaEstampa{1, 2, 274u, TipoCapa::SUELO, PropiedadDeCasilla::DECORABLE},
             CasillaEstampa{2, 2, 275u, TipoCapa::SUELO, PropiedadDeCasilla::DECORABLE}}};

        const DefinicionEstampa ESTAMPA_CAVERNA_ZONA_ADOQUIN = {
            TipoEstampa::CAVERNA_ZONA_ADOQUIN,
            "Zona de Adoquines",
            3,
            3,
            {CasillaEstampa{
                 0,
                 0,
                 2u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 1,
                 0,
                 3u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 2,
                 0,
                 4u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 0,
                 1,
                 18u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 1,
                 1,
                 19u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 2,
                 1,
                 20u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 0,
                 2,
                 34u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 1,
                 2,
                 35u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 2,
                 2,
                 36u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL}}};

        const DefinicionEstampa ESTAMPA_CAVERNA_PARCHE_TIERRA = {
            TipoEstampa::CAVERNA_PARCHE_TIERRA,
            "Parche de Tierra",
            3,
            3,
            {CasillaEstampa{
                 0,
                 0,
                 202u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 1,
                 0,
                 203u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 2,
                 0,
                 204u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 0,
                 1,
                 218u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 1,
                 1,
                 219u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 2,
                 1,
                 220u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 0,
                 2,
                 234u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 1,
                 2,
                 235u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
             CasillaEstampa{
                 2,
                 2,
                 236u,
                 TipoCapa::SUELO,
                 PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL}}};

        const DefinicionEstampa ESTAMPA_CAVERNA_VIA_HORIZONTAL = {
            TipoEstampa::CAVERNA_VIA_HORIZONTAL,
            "Via Minera (Horizontal) [R]",
            3,
            1,
            {CasillaEstampa{0, 0, 211u, TipoCapa::SUELO, PropiedadDeCasilla::DECORABLE},
             CasillaEstampa{1, 0, 211u, TipoCapa::SUELO, PropiedadDeCasilla::DECORABLE},
             CasillaEstampa{2, 0, 211u, TipoCapa::SUELO, PropiedadDeCasilla::DECORABLE}}};

        const DefinicionEstampa ESTAMPA_CAVERNA_VIA_VERTICAL = {
            TipoEstampa::CAVERNA_VIA_VERTICAL,
            "Via Minera (Vertical) [R]",
            1,
            3,
            {CasillaEstampa{0, 0, 210u, TipoCapa::SUELO, PropiedadDeCasilla::DECORABLE},
             CasillaEstampa{0, 1, 210u, TipoCapa::SUELO, PropiedadDeCasilla::DECORABLE},
             CasillaEstampa{0, 2, 210u, TipoCapa::SUELO, PropiedadDeCasilla::DECORABLE}}};

        const DefinicionEstampa ESTAMPA_CAVERNA_CARTEL_PELIGRO = {
            TipoEstampa::CAVERNA_CARTEL_PELIGRO,
            "Cartel de Peligro",
            1,
            2,
            {CasillaEstampa{0, 0, 17u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 33u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA}}};

        const DefinicionEstampa ESTAMPA_CAVERNA_VAGONETA_CARBON = {
            TipoEstampa::CAVERNA_VAGONETA_CARBON,
            "Carrito de Carbón",
            2,
            2,
            {CasillaEstampa{0, 0, 179u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{1, 0, 209u, TipoCapa::FRENTE, PropiedadDeCasilla::NINGUNA},
             CasillaEstampa{0, 1, 195u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 1, 225u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA}}};

        const DefinicionEstampa ESTAMPA_CAVERNA_MESA_Y_BARRIL = {
            TipoEstampa::CAVERNA_MESA_Y_BARRIL,
            "Mesa y Barril",
            2,
            1,
            {CasillaEstampa{0, 0, 239u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA},
             CasillaEstampa{1, 0, 240u, TipoCapa::ESTRUCTURAS, PropiedadDeCasilla::BLOQUEA}}};

        return std::map<TipoEstampa, DefinicionEstampa>{
            {TipoEstampa::ESTANQUE_NATURAL, ESTAMPA_ESTANQUE_NATURAL},
            {TipoEstampa::CAMINO_RECTO_HORIZONTAL, ESTAMPA_CAMINO_RECTO_HORIZONTAL},
            {TipoEstampa::CAMINO_RECTO_VERTICAL, ESTAMPA_CAMINO_RECTO_VERTICAL},
            {TipoEstampa::CAMINO_UNION_T_NORTE, ESTAMPA_CAMINO_UNION_T_NORTE},
            {TipoEstampa::CAMINO_UNION_T_SUR, ESTAMPA_CAMINO_UNION_T_SUR},
            {TipoEstampa::CAMINO_UNION_T_OESTE, ESTAMPA_CAMINO_UNION_T_OESTE},
            {TipoEstampa::CAMINO_UNION_T_ESTE, ESTAMPA_CAMINO_UNION_T_ESTE},
            {TipoEstampa::CAMINO_CRUZ, ESTAMPA_CAMINO_CRUZ},
            {TipoEstampa::CAMINO_ESQUINA_NOROESTE, ESTAMPA_CAMINO_ESQUINA_NOROESTE},
            {TipoEstampa::CAMINO_ESQUINA_NORESTE, ESTAMPA_CAMINO_ESQUINA_NORESTE},
            {TipoEstampa::CAMINO_ESQUINA_SUDOESTE, ESTAMPA_CAMINO_ESQUINA_SUDOESTE},
            {TipoEstampa::CAMINO_ESQUINA_SUDESTE, ESTAMPA_CAMINO_ESQUINA_SUDESTE},
            {TipoEstampa::FAROLA_URBANA, ESTAMPA_FAROLA_URBANA},
            {TipoEstampa::CASA_CELESTE, ESTAMPA_CASA_CELESTE},
            {TipoEstampa::TRAILER_PAM, ESTAMPA_TRAILER_PAM},
            {TipoEstampa::MERCADO_MESA_FRUTAS, ESTAMPA_MERCADO_MESA_FRUTAS},
            {TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO, ESTAMPA_MERCADO_MOSTRADOR_IZQUIERDO},
            {TipoEstampa::MERCADO_MOSTRADOR_DERECHO, ESTAMPA_MERCADO_MOSTRADOR_DERECHO},
            {TipoEstampa::MERCADO_PUESTO_IZQUIERDO, ESTAMPA_MERCADO_PUESTO_IZQUIERDO},
            {TipoEstampa::MERCADO_PUESTO_DERECHO, ESTAMPA_MERCADO_PUESTO_DERECHO},
            {TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA, ESTAMPA_MERCADO_ESTANTERIA_IZQUIERDA},
            {TipoEstampa::MERCADO_ESTANTERIA_DERECHA, ESTAMPA_MERCADO_ESTANTERIA_DERECHA},
            {TipoEstampa::MERCADO_PLANTA_MACETA, ESTAMPA_MERCADO_PLANTA_MACETA},
            {TipoEstampa::CAVERNA_POZO_AGUA, ESTAMPA_CAVERNA_POZO_AGUA},
            {TipoEstampa::CAVERNA_PUENTE_MADERA, ESTAMPA_CAVERNA_PUENTE_MADERA},
            {TipoEstampa::CAVERNA_ZONA_ADOQUIN, ESTAMPA_CAVERNA_ZONA_ADOQUIN},
            {TipoEstampa::CAVERNA_PARCHE_TIERRA, ESTAMPA_CAVERNA_PARCHE_TIERRA},
            {TipoEstampa::CAVERNA_VIA_HORIZONTAL, ESTAMPA_CAVERNA_VIA_HORIZONTAL},
            {TipoEstampa::CAVERNA_VIA_VERTICAL, ESTAMPA_CAVERNA_VIA_VERTICAL},
            {TipoEstampa::CAVERNA_CARTEL_PELIGRO, ESTAMPA_CAVERNA_CARTEL_PELIGRO},
            {TipoEstampa::CAVERNA_VAGONETA_CARBON, ESTAMPA_CAVERNA_VAGONETA_CARBON},
            {TipoEstampa::CAVERNA_MESA_Y_BARRIL, ESTAMPA_CAVERNA_MESA_Y_BARRIL}};
    }();
    return MAPA_ESTAMPAS;
}

const std::map<SectorActual, std::vector<DefinicionEstampa>>&
CatalogoDeEstampas::obtener_estampas_por_sector() {
    static const std::map<SectorActual, std::vector<DefinicionEstampa>> ESTAMPAS_POR_SECTOR = {
        {SectorActual::GRANJA, {obtener_estampa(TipoEstampa::ESTANQUE_NATURAL)}},
        {SectorActual::PUEBLO,
         {obtener_estampa(TipoEstampa::CASA_CELESTE),
          obtener_estampa(TipoEstampa::TRAILER_PAM),
          obtener_estampa(TipoEstampa::CAMINO_RECTO_HORIZONTAL),
          obtener_estampa(TipoEstampa::CAMINO_UNION_T_NORTE),
          obtener_estampa(TipoEstampa::CAMINO_ESQUINA_NOROESTE),
          obtener_estampa(TipoEstampa::CAMINO_CRUZ),
          obtener_estampa(TipoEstampa::FAROLA_URBANA)}},
        {SectorActual::CAVERNA,
         {obtener_estampa(TipoEstampa::CAVERNA_POZO_AGUA),
          obtener_estampa(TipoEstampa::CAVERNA_PUENTE_MADERA),
          obtener_estampa(TipoEstampa::CAVERNA_ZONA_ADOQUIN),
          obtener_estampa(TipoEstampa::CAVERNA_PARCHE_TIERRA),
          obtener_estampa(TipoEstampa::CAVERNA_VIA_HORIZONTAL),
          obtener_estampa(TipoEstampa::CAVERNA_CARTEL_PELIGRO),
          obtener_estampa(TipoEstampa::CAVERNA_VAGONETA_CARBON),
          obtener_estampa(TipoEstampa::CAVERNA_MESA_Y_BARRIL)}},
        {SectorActual::MERCADO,
         {obtener_estampa(TipoEstampa::MERCADO_MESA_FRUTAS),
          obtener_estampa(TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO),
          obtener_estampa(TipoEstampa::MERCADO_PUESTO_IZQUIERDO),
          obtener_estampa(TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA),
          obtener_estampa(TipoEstampa::MERCADO_PLANTA_MACETA)}}};
    return ESTAMPAS_POR_SECTOR;
}

const DefinicionEstampa& CatalogoDeEstampas::obtener_estampa(TipoEstampa tipo) {
    const auto& mapa = obtener_mapa_estampas();
    auto iterador = mapa.find(tipo);
    if (iterador == mapa.end()) {
        throw std::runtime_error(
            "El tipo de estampa solicitado no se encuentra registrado en el catalogo.");
    }
    return iterador->second;
}

const std::vector<DefinicionEstampa>& CatalogoDeEstampas::listar_estampas_por_sector(
    SectorActual sector) {
    static const std::vector<DefinicionEstampa> VACIO;
    const auto& mapa = obtener_estampas_por_sector();
    auto iterador = mapa.find(sector);
    if (iterador != mapa.end()) {
        return iterador->second;
    }
    return VACIO;
}

TipoEstampa CatalogoDeEstampas::rotar_estampa(TipoEstampa tipo) {
    switch (tipo) {
        case TipoEstampa::CAMINO_RECTO_HORIZONTAL:
            return TipoEstampa::CAMINO_RECTO_VERTICAL;
        case TipoEstampa::CAMINO_RECTO_VERTICAL:
            return TipoEstampa::CAMINO_RECTO_HORIZONTAL;
        case TipoEstampa::CAMINO_UNION_T_NORTE:
            return TipoEstampa::CAMINO_UNION_T_ESTE;
        case TipoEstampa::CAMINO_UNION_T_ESTE:
            return TipoEstampa::CAMINO_UNION_T_SUR;
        case TipoEstampa::CAMINO_UNION_T_SUR:
            return TipoEstampa::CAMINO_UNION_T_OESTE;
        case TipoEstampa::CAMINO_UNION_T_OESTE:
            return TipoEstampa::CAMINO_UNION_T_NORTE;
        case TipoEstampa::CAMINO_ESQUINA_NOROESTE:
            return TipoEstampa::CAMINO_ESQUINA_NORESTE;
        case TipoEstampa::CAMINO_ESQUINA_NORESTE:
            return TipoEstampa::CAMINO_ESQUINA_SUDESTE;
        case TipoEstampa::CAMINO_ESQUINA_SUDESTE:
            return TipoEstampa::CAMINO_ESQUINA_SUDOESTE;
        case TipoEstampa::CAMINO_ESQUINA_SUDOESTE:
            return TipoEstampa::CAMINO_ESQUINA_NOROESTE;
        case TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO:
            return TipoEstampa::MERCADO_MOSTRADOR_DERECHO;
        case TipoEstampa::MERCADO_MOSTRADOR_DERECHO:
            return TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO;
        case TipoEstampa::MERCADO_PUESTO_IZQUIERDO:
            return TipoEstampa::MERCADO_PUESTO_DERECHO;
        case TipoEstampa::MERCADO_PUESTO_DERECHO:
            return TipoEstampa::MERCADO_PUESTO_IZQUIERDO;
        case TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA:
            return TipoEstampa::MERCADO_ESTANTERIA_DERECHA;
        case TipoEstampa::MERCADO_ESTANTERIA_DERECHA:
            return TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA;
        case TipoEstampa::CAVERNA_VIA_HORIZONTAL:
            return TipoEstampa::CAVERNA_VIA_VERTICAL;
        case TipoEstampa::CAVERNA_VIA_VERTICAL:
            return TipoEstampa::CAVERNA_VIA_HORIZONTAL;
        default:
            return tipo;
    }
}

bool CatalogoDeEstampas::es_tile_de_estanque(uint32_t identificador_tile) {
    switch (identificador_tile) {
        case TILE_AGUA_ESTANQUE:
        case TILE_AGUA_NENUFAR:
        case TILE_AGUA_ONDAS:
        case TILE_AGUA_ROCA:
        case TILE_AGUA_PROFUNDA_NOROESTE:
        case TILE_AGUA_PROFUNDA_NORTE:
        case TILE_AGUA_PROFUNDA_NORESTE:
        case TILE_AGUA_PROFUNDA_OESTE:
        case TILE_AGUA_PROFUNDA_SOMBRA:
        case TILE_AGUA_PROFUNDA_ESTE:
        case TILE_AGUA_PROFUNDA_SUR:
        case TILE_AGUA_BORDE_ESTE:
        case TILE_AGUA_BORDE_SUR:
        case TILE_AGUA_FONDO:
            return true;
        default:
            return false;
    }
}

bool CatalogoDeEstampas::es_estampa_decorativa(TipoEstampa tipo) {
    switch (tipo) {
        case TipoEstampa::FAROLA_URBANA:
        case TipoEstampa::MERCADO_MESA_FRUTAS:
        case TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO:
        case TipoEstampa::MERCADO_MOSTRADOR_DERECHO:
        case TipoEstampa::MERCADO_PUESTO_IZQUIERDO:
        case TipoEstampa::MERCADO_PUESTO_DERECHO:
        case TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA:
        case TipoEstampa::MERCADO_ESTANTERIA_DERECHA:
        case TipoEstampa::MERCADO_PLANTA_MACETA:
        case TipoEstampa::CAVERNA_POZO_AGUA:
        case TipoEstampa::CAVERNA_ANDAMIO_MINERO:
        case TipoEstampa::CAVERNA_CARTEL_PELIGRO:
        case TipoEstampa::CAVERNA_VAGONETA_CARBON:
        case TipoEstampa::CAVERNA_MESA_Y_BARRIL:
            return true;
        default:
            return false;
    }
}

uint32_t CatalogoDeEstampas::obtener_tile_suelo_cueva(int fila_local, int columna_local) {
    static constexpr int ANCHO_CUEVA = 3;
    static constexpr int ALTO_CUEVA = 4;
    static constexpr uint32_t TILES_SUELO_CUEVA[ALTO_CUEVA][ANCHO_CUEVA] = {
        {TILE_PASTO_PERIMETRAL, TILE_PASTO_PERIMETRAL, TILE_PASTO_PERIMETRAL},
        {TILE_CUEVA_INTERIOR_OSCURO, TILE_CUEVA_INTERIOR_OSCURO, TILE_CUEVA_INTERIOR_OSCURO},
        {TILE_CUEVA_INTERIOR_OSCURO, TILE_CUEVA_SUELO_UMBRAL, TILE_CUEVA_INTERIOR_OSCURO},
        {TILE_CUEVA_TIERRA_SALIDA, TILE_CUEVA_TIERRA_SALIDA, TILE_CUEVA_TIERRA_SALIDA}};
    if (fila_local < 0 || fila_local >= ALTO_CUEVA || columna_local < 0 ||
        columna_local >= ANCHO_CUEVA) {
        return 0;
    }
    return TILES_SUELO_CUEVA[fila_local][columna_local];
}

uint32_t CatalogoDeEstampas::obtener_tile_estructuras_cueva(int fila_local, int columna_local) {
    static constexpr int ANCHO_CUEVA = 3;
    static constexpr int ALTO_CUEVA = 4;
    static constexpr uint32_t TILES_ESTRUCTURAS_CUEVA[ALTO_CUEVA][ANCHO_CUEVA] = {
        {TILE_CUEVA_BORDE_SUPERIOR_IZQ,
         TILE_CUEVA_BORDE_SUPERIOR_MED,
         TILE_CUEVA_BORDE_SUPERIOR_DER},
        {TILE_CUEVA_PARED_MED_IZQ, TILE_CUEVA_ARCO_SUPERIOR, TILE_CUEVA_PARED_MED_DER},
        {TILE_CUEVA_PARED_INF_IZQ, 0, TILE_CUEVA_PARED_INF_DER},
        {TILE_CUEVA_BASE_IZQ, 0, TILE_CUEVA_BASE_DER}};
    if (fila_local < 0 || fila_local >= ALTO_CUEVA || columna_local < 0 ||
        columna_local >= ANCHO_CUEVA) {
        return 0;
    }
    return TILES_ESTRUCTURAS_CUEVA[fila_local][columna_local];
}
