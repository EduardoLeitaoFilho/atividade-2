#include "janela_montador.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>

#include "montapc/catalogo.hpp"
#include "montapc/erro.hpp"

JanelaMontador::JanelaMontador(QWidget* pai)
    : QWidget(pai),
      campoLinha(new QLineEdit(this)),
      botaoAdicionar(new QPushButton("Adicionar", this)),
      botaoExigir(new QPushButton("Exigir", this)),
      campoCatalogo(new QLineEdit("catalogo/memorias.txt", this)),
      botaoCarregar(new QPushButton("Carregar catalogo", this)),
      listaDePecas(new QListWidget(this)),
      rotuloStatus(new QLabel("banco vazio: digite um pente no formato modelo;capacidade;tipo", this)) {
    setWindowTitle("Montador de PC - banco de memoria");
    campoLinha->setPlaceholderText("modelo;capacidade;tipo  (ex.: Kingston Fury Beast;16;DDR5)");
    // O resumo da importacao traz o motivo de cada recusa: o status quebra linha em vez de cortar.
    rotuloStatus->setWordWrap(true);

    // Leiaute: uma coluna com duas linhas de controles, a lista e o status.
    auto* linhaPente = new QHBoxLayout;
    linhaPente->addWidget(campoLinha);
    linhaPente->addWidget(botaoAdicionar);
    linhaPente->addWidget(botaoExigir);

    auto* linhaCatalogo = new QHBoxLayout;
    linhaCatalogo->addWidget(campoCatalogo);
    linhaCatalogo->addWidget(botaoCarregar);

    auto* coluna = new QVBoxLayout(this);
    coluna->addLayout(linhaPente);
    coluna->addLayout(linhaCatalogo);
    coluna->addWidget(listaDePecas);
    coluna->addWidget(rotuloStatus);

    // Ligacoes na forma moderna: sinal e slot por ponteiro para membro.
    connect(botaoAdicionar, &QPushButton::clicked, this, &JanelaMontador::adicionar);
    connect(campoLinha, &QLineEdit::returnPressed, this, &JanelaMontador::adicionar);
    connect(botaoExigir, &QPushButton::clicked, this, &JanelaMontador::exigir);
    connect(botaoCarregar, &QPushButton::clicked, this, &JanelaMontador::carregar);
}

void JanelaMontador::mostrarPecas(const BancoDeMemoria& bancoAtual) {
    listaDePecas->clear();
    for (const auto& pente : bancoAtual) {
        // Fronteira: o texto do dominio (std::string) so vira QString aqui.
        listaDePecas->addItem(QString::fromStdString(pente->ficha()));
    }
}

void JanelaMontador::mostrarStatus(const std::string& texto) {
    rotuloStatus->setText(QString::fromStdString(texto));
}

void JanelaMontador::adicionar() {
    if (adicionarPente(banco, campoLinha->text().toStdString(), *this)) {
        campoLinha->clear();
    }
}

void JanelaMontador::exigir() {
    try {
        exigirPente(banco, campoLinha->text().toStdString(), *this);
        campoLinha->clear();
    } catch (const PecaInvalida& erro) {
        QMessageBox::warning(this, "Peca invalida",
                             QString::fromUtf8(erro.what()) + "\n\nmotivo guardado na excecao: " +
                                 QString::fromStdString(std::string(descrever(erro.getMotivo()))));
    }
}

void JanelaMontador::carregar() {
    try {
        importarCatalogo(banco, campoCatalogo->text().toStdString(), *this);
    } catch (const CatalogoInacessivel& erro) {
        QMessageBox::critical(this, "Catalogo inacessivel",
                              QString::fromUtf8(erro.what()) + "\n\ncaminho: " +
                                  QString::fromStdString(erro.getCaminho().string()) +
                                  "\ncodigo de erro: " + QString::number(erro.getCodigo().value()));
    }
}
