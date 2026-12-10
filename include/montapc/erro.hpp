#pragma once

#include <filesystem>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>

// Motivos pelos quais uma linha do catalogo nao descreve um modulo de memoria valido.
enum class Recusa {
    linhaVazia,
    camposErrados,
    capacidadeNaoNumerica,
    capacidadeForaDaFaixa,
    tipoDesconhecido
};

// Traduz o motivo da recusa para texto legivel, sem alocar.
std::string_view descrever(Recusa motivo);

// Raiz dos erros do montador de PC: a mensagem fica guardada no runtime_error.
class ErroDeMontagem : public std::runtime_error {
public:
    // Cria o erro com a mensagem ja montada.
    explicit ErroDeMontagem(const std::string& mensagem);
};

// Erro de conteudo: a linha do catalogo existe, mas nao descreve uma peca valida.
class PecaInvalida final : public ErroDeMontagem {
public:
    // Monta a mensagem na base e guarda o motivo da recusa ao lado.
    PecaInvalida(std::string_view linha, Recusa motivoDaRecusa);

    // Motivo pelo qual a peca foi recusada.
    Recusa getMotivo() const;

private:
    Recusa motivo;
};

// Erro de acesso: nao deu para ler o arquivo do catalogo.
class CatalogoInacessivel final : public ErroDeMontagem {
public:
    // Monta a mensagem na base e guarda o caminho e o codigo de erro ao lado.
    CatalogoInacessivel(std::filesystem::path caminhoDoArquivo, std::error_code codigoDeErro);

    // Caminho do arquivo que nao pode ser lido.
    const std::filesystem::path& getCaminho() const;

    // Codigo de erro do sistema de arquivos.
    std::error_code getCodigo() const;

private:
    std::filesystem::path caminho;
    std::error_code codigo;
};
