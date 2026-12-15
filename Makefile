# Makefile fino: so chama o CMake.
BUILD   := build
EXE     := $(BUILD)/montapc
EXE_GUI := $(BUILD)/montapc_gui

# A GUI so e ligada ou desligada quando se pede: make GUI=ON ou make GUI=OFF.
# Sem GUI=..., o CMake mantem a escolha ja guardada em build/ (na primeira vez, ligada).
OPCAO_GUI := $(if $(GUI),-DMONTAPC_GUI=$(GUI),)

.PHONY: all sem-gui roda roda-gui verifica limpa

# make: configura e compila o nucleo e os front-ends (montapc e, com a GUI ligada, montapc_gui)
all:
	cmake -S . -B $(BUILD) $(OPCAO_GUI)
	cmake --build $(BUILD)

# make sem-gui: so o nucleo e o terminal; o Qt nao e procurado (e continua desligado nos proximos make)
sem-gui:
	$(MAKE) all GUI=OFF

# make roda: compila e executa a demonstracao no terminal
roda: all
	./$(EXE)

# make roda-gui: liga a GUI, compila e abre a janela
roda-gui:
	$(MAKE) all GUI=ON
	./$(EXE_GUI)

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
