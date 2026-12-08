LC      = pdflatex
main    = support

parts   = $(wildcard parts/*.tex)
styles  = $(wildcard styles/*.*)
texmf   = $(HOME)/texmf/tex/thesestyles

opts    = 
toclean = log lof lot bbl blg aux pdf idx toc brf lbl loa out

all: $(main).pdf
	gv $(main).pdf || acroread  $(main).pdf || evince $(main).pdf || xpdf  $(main).pdf  || open  $(main).pdf &

$(texmf):
	@if [ ! -d $(HOME)/texmf ]; then mkdir -m 700 $(HOME)/texmf; fi
	@if [ ! -d $(HOME)/texmf/tex ]; then mkdir -m 700 $(HOME)/texmf/tex; fi
	@if [ ! -h $(texmf) ]; then ln -s $(PWD)/styles $(texmf); fi

$(main).pdf: $(main).tex $(main).bib $(parts) $(styles) $(texmf)
	@$(LC) $(opts) $(main) || echo "Installez tetex-extra !!!!!"
	@bibtex $(main)
	@$(LC) $(opts) $(main)
	@$(LC) $(opts) $(main)

clean:
	@for i in $(toclean); do rm -f $(main).$$i; done
	@for i in $(toclean); do rm -f resume6000.$$i; done
	@for i in $(toclean); do rm -f resume1700.$$i; done
	@rm -f *~ $(texmf)
	@make -C parts clean
	@make -C styles clean
