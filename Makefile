# Makefile fino: so chama o CMake.
BUILD := build
EXE   := $(BUILD)/montapc

.PHONY: all roda verifica limpa

# make: configura e compila
all:
	cmake -S . -B $(BUILD)
	cmake --build $(BUILD)

# make roda: compila e executa a demonstracao
roda: all
	./$(EXE)

# make verifica: compila com -Werror, roda e confere que a ultima linha e vivos=0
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
