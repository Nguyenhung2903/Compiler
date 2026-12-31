PDF = Slide_V0_V1_V2.pdf
.PHONY: all clean
all: $(PDF)
$(PDF): Slide_V0_V1_V2.tex $(shell find examples -type f)
	mkdir -p .build
	xelatex -interaction=nonstopmode -halt-on-error -output-directory=.build $<
	xelatex -interaction=nonstopmode -halt-on-error -output-directory=.build $<
	cp .build/Slide_V0_V1_V2.pdf $@
clean:
	rm -rf .build
