# Makefile fino: so chama o CMake.
BUILD := build
EXE   := $(BUILD)/montapc
GUI   := $(BUILD)/montapc_gui

.PHONY: all sem-gui roda roda-gui verifica limpa

# make: configura e compila o nucleo e os dois front-ends (montapc e montapc_gui)
all:
	cmake -S . -B $(BUILD) -DMONTAPC_GUI=ON
	cmake --build $(BUILD)

# make sem-gui: so o nucleo e o terminal; o Qt nao e procurado
sem-gui:
	cmake -S . -B $(BUILD) -DMONTAPC_GUI=OFF
	cmake --build $(BUILD)

# make roda: compila e executa a demonstracao no terminal
roda: all
	./$(EXE)

# make roda-gui: compila e abre a janela
roda-gui: all
	./$(GUI)

# make verifica: compila com -Werror, roda o terminal e confere que a ultima linha e vivos=0
verifica: all
	./$(EXE) > $(BUILD)/saida.txt
	@ultima="$$(tail -n 1 $(BUILD)/saida.txt)"; \
	if [ "$$ultima" = "vivos=0" ]; then \
		echo "verifica: OK (ultima linha: vivos=0)"; \
	else \
		echo "verifica: FALHOU (ultima linha: '$$ultima')"; exit 1; \
	fi

# make limpa: apaga a pasta de compilacao
limpa:
	rm -rf $(BUILD)
