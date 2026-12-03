SHELL := /bin/sh

MAIN := dziennik_projektu
TEX := $(MAIN).tex
BUILD_DIR := build
OUTPUT_DIR := ../output/pdf
PDF := $(OUTPUT_DIR)/$(MAIN).pdf
SOURCES := $(TEX) evan.sty $(wildcard sekcje/*.tex) $(wildcard assets/*)

.PHONY: all pdf watch clean distclean help

all: pdf

pdf: $(PDF)

$(PDF): $(SOURCES)
	@mkdir -p $(BUILD_DIR) $(OUTPUT_DIR)
	latexmk -xelatex -interaction=nonstopmode -halt-on-error \
		-outdir=$(BUILD_DIR) $(TEX)
	cp $(BUILD_DIR)/$(MAIN).pdf $(PDF)
	@printf 'Gotowy dokument: %s\n' "$(PDF)"

watch:
	@mkdir -p $(BUILD_DIR) $(OUTPUT_DIR)
	latexmk -xelatex -pvc -interaction=nonstopmode \
		-outdir=$(BUILD_DIR) $(TEX)

clean:
	latexmk -C -outdir=$(BUILD_DIR) $(TEX)

distclean: clean
	rm -f $(PDF)

help:
	@printf '%s\n' \
		'make          - buduje PDF' \
		'make watch    - przebudowuje PDF po zmianie plikow' \
		'make clean    - usuwa pliki pomocnicze LaTeX' \
		'make distclean - usuwa takze wynikowy PDF'
