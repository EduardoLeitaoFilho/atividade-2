#pragma once

#include <QWidget>

#include <string>

#include "montapc/configuracao.hpp"
#include "montapc/painel.hpp"

class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;

// Janela do montador: monta um banco de memoria e mostra as pecas e o estado dele.
// QWidget vem primeiro (o moc exige); Painel e o contrato que o terminal tambem cumpre.
class JanelaMontador final : public QWidget, public Painel {
    Q_OBJECT

public:
    // Cria a janela e monta os widgets e as ligacoes.
    explicit JanelaMontador(QWidget* pai = nullptr);

    // Reconstroi a lista a partir do banco: a lista e reflexo da colecao, nao uma copia dela.
    void mostrarPecas(const BancoDeMemoria& bancoAtual) override;

    // Poe o texto no rotulo de status.
    void mostrarStatus(const std::string& texto) override;

private slots:
    // Tenta instalar o pente digitado; uma recusa vira texto no status.
    void adicionar();

    // Exige o pente digitado; se a linha nao serve, a excecao vira um dialogo.
    void exigir();

    // Importa o arquivo do catalogo; se nao der para le-lo, a excecao vira um dialogo.
    void carregar();

private:
    // Os pentes instalados: o banco e dono deles (unique_ptr), a janela e dona do banco.
    BancoDeMemoria banco;

    // Os widgets: a janela e dona deles pela arvore de objetos do Qt.
    QLineEdit* campoLinha;
    QPushButton* botaoAdicionar;
    QPushButton* botaoExigir;
    QLineEdit* campoCatalogo;
    QPushButton* botaoCarregar;
    QListWidget* listaDePecas;
    QLabel* rotuloStatus;
};
