# Bao cao LaTeX: chi build PDF, khong chay compiler KPL hay test.
PDF = Bao_cao_RISCV_KPL_Nguyen_Xuan_Hung_20235742.pdf
TEX = main.tex $(wildcard sections/*.tex) $(wildcard evidence/*.tex)
.PHONY: all clean
all: $(PDF)
$(PDF): $(TEX) $(wildcard evidence/swap/*) $(wildcard evidence/snippets/*/*.s)
	mkdir -p .build
	xelatex -interaction=nonstopmode -halt-on-error -output-directory=.build main.tex
	xelatex -interaction=nonstopmode -halt-on-error -output-directory=.build main.tex
	cp .build/main.pdf $(PDF)
clean:
	rm -rf .build
