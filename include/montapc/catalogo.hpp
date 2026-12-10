#pragma once

// Leitura do catalogo de pecas: cada linha descreve um modulo de memoria no formato modelo;capacidade;tipo.

#include <filesystem>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <variant>

#include "montapc/erro.hpp"
#include "montapc/memoria.hpp"

// Ou o modulo de memoria lido, ou o motivo pelo qual a linha foi recusada.
using ResultadoDeMemoria = std::variant<std::unique_ptr<Memoria>, Recusa>;

// Promete RESPONDER se a linha serve: devolve o modulo ou o motivo da recusa.
ResultadoDeMemoria interpretarMemoria(std::string_view linha);

// Promete DEVOLVER um modulo: reaproveita interpretarMemoria e lanca PecaInvalida se a linha nao serve.
std::unique_ptr<Memoria> exigirMemoria(std::string_view linha);

// Responde se ha um catalogo no caminho: devolve o texto dele, ou nullopt se o arquivo nao existe.
std::optional<std::string> carregarCatalogo(const std::filesystem::path& caminho);

// Promete devolver o texto do catalogo: lanca CatalogoInacessivel se nao conseguir le-lo.
std::string carregarCatalogoOuLancar(const std::filesystem::path& caminho);
