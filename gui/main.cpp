/* Montador de PC, front-end grafico: a mesma biblioteca de nucleo do terminal,
apresentada numa janela Qt Widgets. */

#include <QApplication>

#include "janela_montador.hpp"

int main(int argc, char* argv[]) {
    QApplication aplicacao(argc, argv);
    JanelaMontador janela;
    janela.show();
    return aplicacao.exec();
}
