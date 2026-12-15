#pragma once

// Contador de instancias generico (CRTP): a classe T herda de ContadorDeInstancias<T>
// e, como cada T gera um tipo diferente, cada classe ganha os seus proprios contadores.
template <typename T>
class ContadorDeInstancias {
public:
    // Numero de objetos de T que existem agora.
    inline static int vivos = 0;
    // Numero de objetos de T ja criados no programa.
    inline static int criados = 0;

protected:
    // Protegido e nao virtual: esta base nao e usada por ponteiro, entao nao paga destrutor virtual.
    ContadorDeInstancias() noexcept {
        ++vivos;
        ++criados;
    }

    // Copiar tambem e nascer: a copia conta como um objeto novo.
    ContadorDeInstancias(const ContadorDeInstancias&) noexcept {
        ++vivos;
        ++criados;
    }

    // Atribuir nao cria nem destroi objeto: nada a contar.
    ContadorDeInstancias& operator=(const ContadorDeInstancias&) noexcept {
        return *this;
    }

    // Cada objeto destruido sai da conta dos vivos.
    ~ContadorDeInstancias() noexcept {
        --vivos;
    }
};
