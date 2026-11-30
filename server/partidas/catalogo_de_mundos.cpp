#include "catalogo_de_mundos.h"

#include <algorithm>
#include <exception>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#include "../../common/editor/cargador_de_mundo_tmx.h"
#include "../../common/editor/validador_de_mundo.h"

bool CatalogoDeMundos::validar_mundo(
    const std::string& ruta_carpeta, const std::string& nombre) const {
    try {
        const ResultadoValidacion resultado =
            ValidadorDeMundo::validar(CargadorDeMundoTMX::cargar_mundo(ruta_carpeta));
        if (!resultado.es_valido) {
            std::cerr << "[mundos] '" << nombre << "' no es valido y no se ofrece\n";
            return false;
        }
        return true;
    } catch (const std::exception& excepcion) {
        std::cerr << "[mundos] no se pudo abrir '" << nombre << "': " << excepcion.what() << "\n";
        return false;
    }
}

std::vector<std::string> CatalogoDeMundos::listar() const {
    std::vector<std::string> mundos;
    std::error_code error;
    if (!std::filesystem::is_directory(CARPETA_DE_MUNDOS, error)) {
        return mundos;
    }
    for (const auto& entrada : std::filesystem::directory_iterator(CARPETA_DE_MUNDOS, error)) {
        if (!entrada.is_directory()) {
            continue;
        }
        const std::string nombre = entrada.path().filename().string();
        if (validar_mundo(entrada.path().string(), nombre)) {
            mundos.push_back(nombre);
        }
    }
    std::sort(mundos.begin(), mundos.end());
    return mundos;
}

bool CatalogoDeMundos::es_valido(const std::string& nombre_mundo) const {
    if (nombre_mundo.empty() || nombre_mundo == NOMBRE_DEL_MUNDO_ESTANDAR) {
        return true;
    }
    if (nombre_mundo == "." || nombre_mundo == ".." ||
        nombre_mundo.find('/') != std::string::npos ||
        nombre_mundo.find('\\') != std::string::npos) {
        return false;
    }
    std::error_code error;
    const std::filesystem::path ruta = std::filesystem::path(CARPETA_DE_MUNDOS) / nombre_mundo;
    if (!std::filesystem::is_directory(ruta, error)) {
        return false;
    }
    return validar_mundo(ruta.string(), nombre_mundo);
}
