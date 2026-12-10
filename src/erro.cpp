#include "montapc/erro.hpp"

#include <utility>

std::string_view descrever(Recusa motivo) {
    // Sem default: se um motivo novo nao for tratado aqui, o compilador avisa (-Wswitch).
    switch (motivo) {
        case Recusa::linhaVazia:
            return "linha vazia";
        case Recusa::camposErrados:
            return "a linha precisa de 3 campos: modelo;capacidade;tipo";
        case Recusa::capacidadeNaoNumerica:
            return "capacidade nao e numero";
        case Recusa::capacidadeForaDaFaixa:
            return "capacidade fora de 4..64 GB";
        case Recusa::tipoDesconhecido:
            return "tipo de memoria desconhecido (use DDR4 ou DDR5)";
    }
    return "motivo desconhecido";
}

ErroDeMontagem::ErroDeMontagem(const std::string& mensagem) : std::runtime_error(mensagem) {}

PecaInvalida::PecaInvalida(std::string_view linha, Recusa motivoDaRecusa)
    : ErroDeMontagem("peca invalida \"" + std::string(linha) + "\": " + std::string(descrever(motivoDaRecusa))),
      motivo(motivoDaRecusa) {}

Recusa PecaInvalida::getMotivo() const {
    return motivo;
}

CatalogoInacessivel::CatalogoInacessivel(std::filesystem::path caminhoDoArquivo, std::error_code codigoDeErro)
    : ErroDeMontagem("nao foi possivel ler o catalogo " + caminhoDoArquivo.string() + ": " +
                     codigoDeErro.message()),
      caminho(std::move(caminhoDoArquivo)),
      codigo(codigoDeErro) {}

const std::filesystem::path& CatalogoInacessivel::getCaminho() const {
    return caminho;
}

std::error_code CatalogoInacessivel::getCodigo() const {
    return codigo;
}
