#pragma once

#include <ostream>
#include <string>

// Peca de hardware generica: base abstrata de toda peca que entra num computador.
class Componente {
public:
    // Destrutor virtual: apagar pela base chama o destrutor da peca concreta.
    virtual ~Componente() = default;

    // Base polimorfica nao se copia por valor (copiaria so a parte da base).
    Componente(const Componente&) = delete;
    // Base polimorfica nao se atribui por valor.
    Componente& operator=(const Componente&) = delete;

    // Retorna o modelo comercial da peca.
    const std::string& getModelo() const;

    // Moldura fixa (nao virtual) da ficha tecnica; o conteudo vem de cada peca.
    std::string ficha() const;

    // Descreve as caracteristicas tecnicas proprias de cada tipo de peca.
    virtual std::string especificacao() const = 0;

    // Consumo estimado de energia da peca, em watts.
    virtual int consumoWatts() const = 0;

protected:
    // So as pecas concretas constroem um componente.
    explicit Componente(std::string nomeModelo);

private:
    std::string modelo;
};

// Escreve a ficha tecnica do componente no fluxo de saida.
std::ostream& operator<<(std::ostream& saida, const Componente& peca);
