#include "montapc/catalogo.hpp"

#include <fstream>
#include <sstream>
#include <utility>

ResultadoDeMemoria interpretarMemoria(std::string_view linha) {
    // Toda a validacao acontece ANTES de criar a Memoria: nada e alocado ate se saber
    // que a linha serve, entao uma recusa nao deixa nada para desfazer.
    if (linha.empty()) {
        return Recusa::linhaVazia;
    }

    // Separa os tres campos: modelo;capacidade;tipo.
    const std::size_t primeiro = linha.find(';');
    if (primeiro == std::string_view::npos) {
        return Recusa::camposErrados;
    }
    const std::size_t segundo = linha.find(';', primeiro + 1);
    if (segundo == std::string_view::npos || linha.find(';', segundo + 1) != std::string_view::npos) {
        return Recusa::camposErrados;
    }
    const std::string_view modelo = linha.substr(0, primeiro);
    const std::string_view capacidade = linha.substr(primeiro + 1, segundo - primeiro - 1);
    const std::string_view tipo = linha.substr(segundo + 1);
    if (modelo.empty()) {
        return Recusa::camposErrados;
    }

    // A capacidade tem de ser so digitos.
    if (capacidade.empty()) {
        return Recusa::capacidadeNaoNumerica;
    }
    for (const char c : capacidade) {
        if (c < '0' || c > '9') {
            return Recusa::capacidadeNaoNumerica;
        }
    }

    // Modulos de desktop vao de 4 a 64 GB (mais de 2 digitos ja esta fora da faixa).
    if (capacidade.size() > 2) {
        return Recusa::capacidadeForaDaFaixa;
    }
    int gb = 0;
    for (const char c : capacidade) {
        gb = gb * 10 + (c - '0');
    }
    if (gb < 4 || gb > 64) {
        return Recusa::capacidadeForaDaFaixa;
    }

    // O recomendador so trabalha com as plataformas atuais.
    if (tipo != "DDR4" && tipo != "DDR5") {
        return Recusa::tipoDesconhecido;
    }

    // So agora, com a linha validada, a peca e criada.
    return std::make_unique<Memoria>(std::string(modelo), gb, std::string(tipo));
}

std::unique_ptr<Memoria> exigirMemoria(std::string_view linha) {
    // Valida uma vez so, em interpretarMemoria, e converte a recusa em excecao.
    ResultadoDeMemoria resultado = interpretarMemoria(linha);
    if (const Recusa* motivo = std::get_if<Recusa>(&resultado)) {
        throw PecaInvalida(linha, *motivo);
    }
    return std::move(std::get<std::unique_ptr<Memoria>>(resultado));
}

std::optional<std::string> carregarCatalogo(const std::filesystem::path& caminho) {
    // Sobrecarga com error_code: nao lanca, so responde se ha um arquivo comum ali.
    // (exists nao basta: uma pasta "existe", e abrir uma pasta com ifstream nao falha no Linux.)
    std::error_code codigo;
    if (!std::filesystem::is_regular_file(caminho, codigo)) {
        return std::nullopt;
    }
    std::ifstream arquivo(caminho);
    if (!arquivo) {
        return std::nullopt;
    }
    std::ostringstream texto;
    texto << arquivo.rdbuf();
    return texto.str();
}

bool adicionarPente(BancoDeMemoria& banco, std::string_view linha, Painel& painel) {
    ResultadoDeMemoria resultado = interpretarMemoria(linha);
    if (const Recusa* motivo = std::get_if<Recusa>(&resultado)) {
        // A traducao do motivo e uma so, aqui no nucleo, para qualquer front-end.
        painel.mostrarStatus("recusado: " + std::string(descrever(*motivo)));
        return false;
    }
    banco += std::move(std::get<std::unique_ptr<Memoria>>(resultado));
    painel.mostrarPecas(banco);
    painel.mostrarStatus(banco.resumo());
    return true;
}

void exigirPente(BancoDeMemoria& banco, std::string_view linha, Painel& painel) {
    // Se exigirMemoria lancar, nada foi instalado: o banco fica como estava.
    banco += exigirMemoria(linha);
    painel.mostrarPecas(banco);
    painel.mostrarStatus(banco.resumo());
}

int importarCatalogo(BancoDeMemoria& banco, const std::filesystem::path& caminho, Painel& painel) {
    const std::string texto = carregarCatalogoOuLancar(caminho);
    const std::string_view todas = texto;
    int instalados = 0;
    int recusados = 0;
    int numeroDaLinha = 0;
    // Motivo de cada linha recusada; vai inteiro no resumo final, para nenhum front-end perde-lo.
    std::string motivosDasRecusas;
    std::size_t inicio = 0;
    while (inicio < todas.size()) {
        std::size_t fim = todas.find('\n', inicio);
        if (fim == std::string_view::npos) {
            fim = todas.size();
        }
        std::string_view linha = todas.substr(inicio, fim - inicio);
        inicio = fim + 1;
        ++numeroDaLinha;

        // Aceita arquivo salvo no Windows (\r\n) e ignora linhas em branco.
        if (!linha.empty() && linha.back() == '\r') {
            linha.remove_suffix(1);
        }
        if (linha.empty()) {
            continue;
        }

        ResultadoDeMemoria resultado = interpretarMemoria(linha);
        if (const Recusa* motivo = std::get_if<Recusa>(&resultado)) {
            motivosDasRecusas += (recusados == 0 ? "" : "; ");
            motivosDasRecusas += "linha " + std::to_string(numeroDaLinha) + ": " + std::string(descrever(*motivo));
            ++recusados;
        } else {
            banco += std::move(std::get<std::unique_ptr<Memoria>>(resultado));
            ++instalados;
        }
    }
    painel.mostrarPecas(banco);
    std::string resumo = "catalogo " + caminho.string() + ": " + std::to_string(instalados) +
                         " pente(s) instalado(s), " + std::to_string(recusados) + " linha(s) recusada(s)";
    if (recusados > 0) {
        resumo += " - " + motivosDasRecusas;
    }
    painel.mostrarStatus(resumo);
    return instalados;
}

std::string carregarCatalogoOuLancar(const std::filesystem::path& caminho) {
    std::error_code codigo;
    if (!std::filesystem::is_regular_file(caminho, codigo)) {
        // Sem codigo do sistema: o caminho existe mas nao e arquivo comum (uma pasta), ou nao existe.
        if (!codigo) {
            std::error_code ignorado;
            codigo = std::filesystem::is_directory(caminho, ignorado)
                         ? std::make_error_code(std::errc::is_a_directory)
                         : std::make_error_code(std::errc::no_such_file_or_directory);
        }
        throw CatalogoInacessivel(caminho, codigo);
    }
    std::ifstream arquivo(caminho);
    if (!arquivo) {
        throw CatalogoInacessivel(caminho, std::make_error_code(std::errc::permission_denied));
    }
    std::ostringstream texto;
    texto << arquivo.rdbuf();
    return texto.str();
}
