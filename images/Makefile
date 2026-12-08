SRC         = $(shell ls src/*.png)
TMP_SS      = $(subst .png,.jpg,$(SRC))
JPG_SS      = $(subst src/,,$(TMP_SS))

#DEF_SRC     = -resize 780
DEF_SRC     =
ALL         = $(JPG_SS)

all: $(ALL)

%.jpg: src/%.png
	convert $(DEF_SRC) $< $@

%.pdf: xfig/%.fig
	fig2dev -L pdf -p dummy_arg $< $@

%.pdf: gnuplot/md_mcmd_comp_1d/%.pdf
	@cp -f $< $@

clean:
	@rm -f $(ALL) *~