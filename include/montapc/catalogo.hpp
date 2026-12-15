#pragma once

// Leitura do catalogo de pecas: cada linha descreve um modulo de memoria no formato modelo;capacidade;tipo.

#include <filesystem>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <variant>

#include "montapc/configuracao.hpp"
#include "montapc/erro.hpp"
#include "montapc/memoria.hpp"
#include "montapc/painel.hpp"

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

// Instala no banco o pente descrito pela linha, se ela servir. O painel recebe as pecas e o
// resumo, ou o motivo da recusa traduzido por descrever(). Devolve se o pente foi instalado.
bool adicionarPente(BancoDeMemoria& banco, std::string_view linha, Painel& painel);

// Instala no banco o pente descrito pela linha; lanca PecaInvalida (e o banco nao muda) se ela nao servir.
void exigirPente(BancoDeMemoria& banco, std::string_view linha, Painel& painel);

// Instala no banco todos os pentes validos do arquivo do catalogo. O painel recebe as pecas e um resumo
// com a linha e o motivo de cada recusa. Lanca CatalogoInacessivel se nao conseguir ler o arquivo.
// Devolve quantos pentes foram instalados.
int importarCatalogo(BancoDeMemoria& banco, const std::filesystem::path& caminho, Painel& painel);
